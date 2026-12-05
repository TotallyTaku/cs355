#include <ncurses.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

void rainItOnEm(int);
void finishOf(int);

int main(int argc, char *argv[]) {

  if (argc < 2) {
    printf("Usage: %s speed(1-100)\n", argv[0]);
    return -1;
  }

  // Convert argv[1] to a usable int
  char *endptr;
  long val = strtol(argv[1], &endptr, 10);

  int speed = (int)val;

  signal(SIGINT, finishOf); // cancel out CTRL-C

  rainItOnEm(speed);

  return EXIT_SUCCESS;
}

void rainItOnEm(int time_delay) {

  initscr();   // start curses
  cbreak();    // Disable line buffering
  noecho();    // Don't echo key presses
  curs_set(0); // Hide the cursor

  start_color();
  init_pair(1, COLOR_GREEN, COLOR_BLACK);
  attron(COLOR_PAIR(1));

  int max_x = getmaxx(stdscr);

  char row[max_x + 1];

  srand(time(NULL));

  int delay_ms = (100 - time_delay) * 10;

  while (1) {

    for (int i = 0; i < max_x; i++) {
      int random_num = rand() % 3;

      if (random_num == 0) {
        row[i] = '0';
      } else if (random_num == 1) {
        row[i] = '1';
      } else {
        row[i] = ' ';
      }
    }
    row[max_x] = '\0'; // terminate string

    move(0, 0);
    insertln();
    mvprintw(0, 0, "%s", row);
    refresh();

    // simulate time delay
    usleep(delay_ms * 1000);
  }
}

void finishOf(int signalNum) {

  clear();
  refresh();
  endwin();
  exit(0);
}
