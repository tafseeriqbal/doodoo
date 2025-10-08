
#include <ncurses.h>

#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "calendar.h"

struct Task {
  std::string title;
  std::string scheduled;
  std::string deadline;
};

std::string getFilePath() {
  const char* homeDir = std::getenv("HOME");
  if (!homeDir) {
    return "";
  }
  std::string configPath = std::string(homeDir) + "/.config/doodoo/config";

  std::ifstream configFile(configPath);
  if (!configFile) {
    return "";
  }

  std::string line;
  while (std::getline(configFile, line)) {
    if (line.rfind("org_file=", 0) == 0) {
      return line.substr(9);
    }
  }

  return "";
}

std::vector<Task> loadTasks(const std::string& path) {
  std::vector<Task> tasks;
  std::ifstream file(path);
  if (!file) {
    return tasks;
  }

  std::string line;
  Task current;

  while (std::getline(file, line)) {
    if (line.rfind("* TODO", 0) == 0) {
      // Save previous task if exists
      if (!current.title.empty()) {
        tasks.push_back(current);
        current = {};
      }
      // Extract task title
      if (line.length() > 7) {
        current.title = line.substr(7);
      } else {
        current.title = "No Title";
      }
    } else if (line.find("SCHEDULED:") != std::string::npos) {
      current.scheduled = line;
    } else if (line.find("DEADLINE:") != std::string::npos) {
      current.deadline = line;
    }
  }

  // Don't forget the last task
  if (!current.title.empty()) {
    tasks.push_back(current);
  }

  return tasks;
}

void viewTodos() {
  std::string orgPath = getFilePath();
  if (orgPath.empty()) {
    std::cout << "Org file not configured\n";
    std::cout << "Run: doodoo --config /path/to/tasks.org\n";
    return;
  }
  std::vector<Task> tasks = loadTasks(orgPath);
  if (tasks.empty()) {
    std::cout << "No TODOs found in " << orgPath << "\n";
    return;
  }

  initscr();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE);

  int highlight = 0;
  int scrollOffset = 0;
  int height, width;

  while (true) {
    getmaxyx(stdscr, height, width);
    clear();

    // Simple header
    attron(A_BOLD);
    mvprintw(1, 2, "TODO");
    attroff(A_BOLD);

    mvprintw(1, width - 15, "%d of %d", highlight + 1, (int)tasks.size());
    mvhline(2, 0, '-', width);

    // Calculate visible area
    int contentStart = 4;
    int contentHeight = height - 7;
    int currentY = contentStart;
    int lastVisible = -1;

    // Render tasks
    for (int i = 0; i < static_cast<int>(tasks.size()); ++i) {
      int taskHeight = 2;
      if (!tasks[i].scheduled.empty()) taskHeight++;
      if (!tasks[i].deadline.empty()) taskHeight++;

      if (i < scrollOffset) continue;
      if (currentY + taskHeight > contentStart + contentHeight) break;

      lastVisible = i;

      // Task title
      if (i == highlight) {
        attron(A_REVERSE);
        mvprintw(currentY, 2, " %d. %s", i + 1, tasks[i].title.c_str());
        attroff(A_REVERSE);
      } else {
        mvprintw(currentY, 2, " %d. %s", i + 1, tasks[i].title.c_str());
      }
      currentY++;

      // Metadata
      if (!tasks[i].scheduled.empty()) {
        attron(A_DIM);
        mvprintw(currentY, 6, "%s", tasks[i].scheduled.c_str());
        attroff(A_DIM);
        currentY++;
      }
      if (!tasks[i].deadline.empty()) {
        attron(A_DIM);
        mvprintw(currentY, 6, "%s", tasks[i].deadline.c_str());
        attroff(A_DIM);
        currentY++;
      }

      currentY++;
    }

    // Scroll indicators
    if (scrollOffset > 0) {
      mvprintw(3, width - 10, "^ more ^");
    }
    if (lastVisible < static_cast<int>(tasks.size()) - 1) {
      mvprintw(height - 3, width - 10, "v more v");
    }

    // Footer
    mvhline(height - 2, 0, '-', width);
    mvprintw(height - 1, 2, "arrows/ws: navigate | q: quit");

    refresh();

    // Handle input
    int ch = getch();
    if (ch == 'q' || ch == 'Q') {
      break;
    } else if ((ch == 'w' || ch == KEY_UP) && highlight > 0) {
      highlight--;
      if (highlight < scrollOffset) {
        scrollOffset--;
      }
    } else if ((ch == 's' || ch == KEY_DOWN) &&
               highlight < static_cast<int>(tasks.size()) - 1) {
      highlight++;
      if (lastVisible >= 0 && highlight > lastVisible) {
        scrollOffset++;
      }
    }
  }

  endwin();
}

void listTodos() {
  std::string orgPath = getFilePath();
  if (orgPath.empty()) {
    std::cout << "Org file not configured\n";
    std::cout << "Run: doodoo --config /path/to/tasks.org\n";
    return;
  }

  std::vector<Task> tasks = loadTasks(orgPath);
  if (tasks.empty()) {
    std::cout << "No TODOs found in " << orgPath << "\n";
    return;
  }

  for (size_t i = 0; i < tasks.size(); i++) {
    std::cout << "[" << (i + 1) << "] " << tasks[i].title;

    bool hasMeta = false;
    if (!tasks[i].scheduled.empty() || !tasks[i].deadline.empty()) {
      std::cout << " (";
      hasMeta = true;
    }

    if (!tasks[i].scheduled.empty()) {
      std::string scheduled = tasks[i].scheduled;
      size_t start = scheduled.find_first_not_of(" \t");
      if (start != std::string::npos) {
        scheduled = scheduled.substr(start);
      }
      std::cout << scheduled;
    }

    if (!tasks[i].scheduled.empty() && !tasks[i].deadline.empty()) {
      std::cout << ", ";
    }

    if (!tasks[i].deadline.empty()) {
      std::string deadline = tasks[i].deadline;
      size_t start = deadline.find_first_not_of(" \t");
      if (start != std::string::npos) {
        deadline = deadline.substr(start);
      }
      std::cout << deadline;
    }

    if (hasMeta) {
      std::cout << ")";
    }

    std::cout << "\n";
  }
}

void markTaskDone(int taskNumber) {
  std::string orgPath = getFilePath();
  if (orgPath.empty()) {
    std::cout << "Org file not configured\n";
    std::cout << "Run: doodoo --config /path/to/tasks.org\n";
    return;
  }

  std::ifstream file(orgPath);
  if (!file) {
    std::cerr << "Could not open org file for reading\n";
    return;
  }

  std::vector<std::string> lines;
  std::string line;
  while (std::getline(file, line)) {
    lines.push_back(line);
  }
  file.close();

  int todoCount = 0;
  bool found = false;
  for (size_t i = 0; i < lines.size(); i++) {
    if (lines[i].rfind("* TODO", 0) == 0) {
      todoCount++;
      if (todoCount == taskNumber) {
        lines[i].replace(2, 4, "DONE");
        found = true;
        break;
      }
    }
  }

  if (!found) {
    std::cerr << "Task [" << taskNumber << "] not found\n";
    std::cerr << "Run 'doodoo --list' to see available tasks\n";
    return;
  }

  std::string tempPath = orgPath + ".tmp";
  std::ofstream outFile(tempPath);
  if (!outFile) {
    std::cerr << "Could not write to temp file\n";
    return;
  }

  for (const auto& l : lines) {
    outFile << l << "\n";
  }
  outFile.close();

  if (std::rename(tempPath.c_str(), orgPath.c_str()) != 0) {
    std::cerr << "Could not update org file\n";
    std::remove(tempPath.c_str());
    return;
  }

  std::cout << "Marked task [" << taskNumber << "] as DONE\n";
}
