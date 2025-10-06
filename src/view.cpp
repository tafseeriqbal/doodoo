
#include <ncurses.h>

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "calendar.h"

struct Task {
  std::string title;
  std::string meta;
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
    } else if (line.find("DEADLINE:") != std::string::npos ||
               line.find("SCHEDULED:") != std::string::npos) {
      current.meta = line;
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
  int start = 0;
  int height, width;
  getmaxyx(stdscr, height, width);

  while (true) {
    clear();

    mvprintw(1, (width / 2) - 6, "DOODOO LIST");
    mvhline(2, 0, '-', width);

    int maxVisible = height - 5;
    int end = std::min(start + maxVisible, static_cast<int>(tasks.size()));

    for (int i = start; i < end; ++i) {
      int y = 4 + (i - start) * 2;
      if (i == highlight) {
        attron(A_REVERSE);
      }
      mvprintw(y, 4, "%s", tasks[i].title.c_str());
      if (i == highlight) {
        attroff(A_REVERSE);
      }
      if (!tasks[i].meta.empty()) {
        mvprintw(y + 1, 8, "%s", tasks[i].meta.c_str());
      }
    }

    mvprintw(height - 2, 2, "'w/s' or arrows to navigate, 'q' to quit");
    refresh();

    int ch = getch();

    if (ch == 'q' || ch == 'Q') {
      break;
    } else if ((ch == 'w' || ch == KEY_UP) && highlight > 0) {
      highlight--;
      if (highlight < start) {
        start--;
      }
    } else if ((ch == 's' || ch == KEY_DOWN) && highlight < static_cast<int>(tasks.size()) - 1) {
      highlight++;
      if (highlight >= start + maxVisible) {
        start++;
      }
    }
  }

  endwin();
}
