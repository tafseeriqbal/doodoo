
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>

#include "calendar.h"

std::string getOrgFilePath() {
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

void writeConfig(const std::string& path) {
  const char* homeDir = std::getenv("HOME");
  if (!homeDir) {
    std::cerr << "Could not find HOME directory.\n";
    return;
  }
  std::string configDir = std::string(homeDir) + "/.config/doodoo";
  std::system(("mkdir -p " + configDir).c_str());
  std::ofstream configFile(configDir + "/config");
  if (!configFile) {
    std::cerr << "Could not write to config file.\n";
    return;
  }
  configFile << "org_file=" << path << "\n";
  std::cout << "Org file path set to " << path << "\n";
}

void showHelp() {
  std::cout << "Usage:\n";
  std::cout << "  doodoo <task>               Add a simple task\n";
  std::cout
      << "  doodoo <task> --deadline    Add a task with a DEADLINE date\n";
  std::cout
      << "  doodoo <task> --schedule    Add a task with a SCHEDULED date\n";
  std::cout << "  doodoo <task> --both        Add a task with SCHEDULED and "
               "DEADLINE\n";
  std::cout
      << "  doodoo --view               View all tasks in ncurses window\n";
  std::cout << "  doodoo --list		      List all tasks\n";
  std::cout << "  doodoo --done <n>           Mark task as DONE\n";
  std::cout << "  doodoo --config <path>      Configure your Org file path\n";
  std::cout << "  doodoo --help               Show this help menu\n";
  std::cout << "\nExamples:\n";
  std::cout << "  doodoo \"Buy groceries\"\n";
  std::cout << "  doodoo \"Finish project report\" --deadline\n";
  std::cout << "  doodoo \"Gym session\" --schedule\n";
  std::cout << "  doodoo \"Write essay\" --both\n";
  std::cout << "  doodoo --config ~/tasks.org\n";
  std::cout << "  doodoo --view\n";
  std::cout << "  doodoo --list\n";
  std::cout << "  doodoo --done 2\n";
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cout << "Usage: doodoo <task> [--deadline|--schedule]\n";
    return 1;
  }

  // Handle special commands
  if (argc == 3 && std::string(argv[1]) == "--config") {
    writeConfig(argv[2]);
    return 0;
  }

  if (argc == 3 && std::string(argv[1]) == "--done") {
    int taskNum = std::atoi(argv[2]);
    if (taskNum <= 0) {
      std::cerr << "Invalid task number\n";
      return 1;
    }
    markTaskDone(taskNum);
    return 0;
  }

  if (argc == 2 && std::string(argv[1]) == "--view") {
    viewTodos();
    return 0;
  }

  if (argc == 2 && std::string(argv[1]) == "--list") {
    listTodos();
    return 0;
  }

  if (argc == 2 && std::string(argv[1]) == "--help") {
    showHelp();
    return 0;
  }

  // Handle task creation
  std::string lastArg = argv[argc - 1];
  bool hasFlag = (lastArg == "--deadline" || lastArg == "--schedule" ||
                  lastArg == "--both");
  int endIndex = hasFlag ? argc - 1 : argc;

  // Build task string from arguments
  std::string task;
  for (int i = 1; i < endIndex; ++i) {
    if (!task.empty()) {
      task += " ";
    }
    task += argv[i];
  }

  if (task.empty()) {
    std::cout << "Error: Task description cannot be empty\n";
    return 1;
  }

  // Check org file configuration
  std::string orgPath = getOrgFilePath();
  if (orgPath.empty()) {
    std::cout << "Org file not configured\n";
    std::cout << "Usage: 'doodoo --config /path/to/tasks.org'\n";
    return 1;
  }

  // Open file for appending
  std::ofstream file(orgPath, std::ios::app);
  if (!file) {
    std::cerr << "Could not open org file for writing\n";
    return 1;
  }

  // Write task
  file << "* TODO " << task << "\n";

  // Handle date selection for deadline/schedule
  if (hasFlag) {
    if (lastArg == "--both") {
      std::string scheduledDate = selectDate("Select SCHEDULED date:");
      if (scheduledDate.empty()) {
        std::cout << "Task cancelled\n";
        return 0;
      }

      std::string deadlineDate = selectDate("Select DEADLINE date:");
      if (deadlineDate.empty()) {
        std::cout << "Task cancelled\n";
        return 0;
      }

      file << "  SCHEDULED: " << scheduledDate << "\n";
      file << "  DEADLINE: " << deadlineDate << "\n";
    } else {
      std::string date = selectDate();
      if (date.empty()) {
        std::cout << "Task cancelled\n";
        return 0;
      }
      if (lastArg == "--deadline") {
        file << "  DEADLINE: " << date << "\n";
      } else if (lastArg == "--schedule") {
        file << "  SCHEDULED: " << date << "\n";
      }
    }
  }

  file << "\n";
  file.close();

  std::cout << "Task added: " << task << "\n";
  std::cout << "Enter 'doodoo --view' to display tasks\n";

  return 0;
}
