#include <ncurses.h>

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

void draw_calendar(int year, int month, int selectedDay,
                   const std::string& title = "") {
  clear();

  if (!title.empty()) {
    mvprintw(0, 5, "%s", title.c_str());
  }

  std::tm firstDay = {};
  firstDay.tm_year = year - 1900;
  firstDay.tm_mon = month;
  firstDay.tm_mday = 1;
  std::mktime(&firstDay);

  int startDay = firstDay.tm_wday;

  std::tm lastDay = {};
  lastDay.tm_year = year - 1900;
  lastDay.tm_mon = month + 1;
  lastDay.tm_mday = 0;
  std::mktime(&lastDay);

  int daysInMonth = lastDay.tm_mday;

  int row = 5;
  int col = 5 + (startDay * 3);

  for (int i = 1; i <= daysInMonth; i++) {
    if (i == selectedDay) {
      attron(A_REVERSE);
    }
    mvprintw(row, col, "%2d", i);
    if (i == selectedDay) {
      attroff(A_REVERSE);
    }
    col = col + 3;

    if ((startDay + i) % 7 == 0) {
      row = row + 1;
      col = 5;
    }
  }

  const char* months[] = {"January",   "February", "March",    "April",
                          "May",       "June",     "July",     "August",
                          "September", "October",  "November", "December"};

  mvprintw(1, 10, "%s %d", months[month], year);

  mvprintw(3, 5, "Su Mo Tu We Th Fr Sa");

  mvprintw(row + 2, 5,
           "'p' prev month, 'n' next month, Enter to select, 'q' to cancel");

  refresh();
}

std::string selectDate(const std::string& title) {
  initscr();
  curs_set(0);
  keypad(stdscr, TRUE);

  std::time_t now = std::time(nullptr);
  std::tm* localTime = std::localtime(&now);

  int year = localTime->tm_year + 1900;
  int month = localTime->tm_mon;
  int selectedDay = localTime->tm_mday;

  std::string result = "";

  // Calculate days in month for bounds checking
  std::tm lastDay = {};
  lastDay.tm_year = year - 1900;
  lastDay.tm_mon = month + 1;
  lastDay.tm_mday = 0;
  std::mktime(&lastDay);
  int daysInMonth = lastDay.tm_mday;
  bool done = false;

  while (!done) {
    draw_calendar(year, month, selectedDay, title);

    int ch = getch();

    if (ch == KEY_LEFT) {
      if (selectedDay > 1) {
        selectedDay = selectedDay - 1;
      }
    }

    if (ch == KEY_RIGHT) {
      if (selectedDay < daysInMonth) {
        selectedDay = selectedDay + 1;
      }
    }

    if (ch == KEY_UP) {
      if (selectedDay - 7 >= 1) {
        selectedDay = selectedDay - 7;
      }
    }

    if (ch == KEY_DOWN) {
      if ((selectedDay + 7) <= daysInMonth) {
        selectedDay = selectedDay + 7;
      }
    }

    if (ch == 'n' || ch == 'N') {
      month++;
      if (month > 11) {
        month = 0;
        year++;
      }

      lastDay.tm_year = year - 1900;
      lastDay.tm_mon = month + 1;
      lastDay.tm_mday = 0;
      std::mktime(&lastDay);
      daysInMonth = lastDay.tm_mday;

      if (selectedDay > daysInMonth) {
        selectedDay = daysInMonth;
      }
    }

    if (ch == 'p' || ch == 'P') {
      month--;
      if (month < 0) {
        month = 11;
        year--;
      }

      lastDay.tm_year = year - 1900;
      lastDay.tm_mon = month + 1;
      lastDay.tm_mday = 0;
      std::mktime(&lastDay);
      daysInMonth = lastDay.tm_mday;

      if (selectedDay > daysInMonth) {
        selectedDay = daysInMonth;
      }
    }

    if (ch == '\n') {
      std::ostringstream oss;
      oss << "<" << year << "-" << std::setw(2) << std::setfill('0')
          << (month + 1) << "-" << std::setw(2) << std::setfill('0')
          << selectedDay << ">";
      result = oss.str();
      done = true;
    }

    if (ch == 'q') {
      done = true;
    }
  }
  curs_set(1);
  endwin();

  return result;
}
