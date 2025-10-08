#ifndef CALENDAR_H
#define CALENDAR_H
#include <string>

std::string selectDate(const std::string& title = "");
void viewTodos();
void listTodos();
void markTaskDone(int taskNumber);

#endif

