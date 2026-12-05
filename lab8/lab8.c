#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

bool isPrime(int);
void displayCurrentMaxPrime(int);
int *currentMaxPrime(void);

int main(void) {

  int j = 0;
  int *prime = currentMaxPrime();
  struct termios settings;

  // Stop the terminal from printing anything when we do CTRL-C

  tcgetattr(STDIN_FILENO, &settings);
  settings.c_lflag &= ~ECHOCTL; // had to google this
  tcsetattr(STDIN_FILENO, TCSANOW, &settings);

  // setup the handler
  if (signal(SIGINT, displayCurrentMaxPrime) == SIG_ERR) {
    perror("signal() error");
    return 1;
  }

  while (1) {

    if (isPrime(j)) {
      *prime = j;
    }

    j++;
  }
}

/* Holds the largest prime with the static keyword.
 */
int *currentMaxPrime(void) {
  static int prime = -1;
  return &prime;
}

bool isPrime(int num) {

  bool numIsPrime = false;

  if (num < 2) {
    return numIsPrime;
  }

  for (int i = 2; i < num; i++) {

    if (num % i == 0) {
      return numIsPrime;
    }
  }

  numIsPrime = true;
  return isPrime;
}

void displayCurrentMaxPrime(int numToDisplay) {

  struct termios savedSettings;
  struct termios defaultSettings;
  char userChoice;

  printf("%d   Quit? [y/n]? ", *currentMaxPrime());
  fflush(stdout);

  // save current settings
  tcgetattr(STDIN_FILENO, &savedSettings);

  defaultSettings = savedSettings;
  defaultSettings.c_lflag &= ~ICANON;
  defaultSettings.c_cc[VMIN] = 1;
  defaultSettings.c_cc[VTIME] = 0;

  tcsetattr(STDIN_FILENO, TCSANOW, &defaultSettings);

  read(STDIN_FILENO, &userChoice, 1);

  tcsetattr(STDIN_FILENO, TCSANOW, &savedSettings);

  if (userChoice == 'y' || userChoice == 'Y') {

    savedSettings.c_lflag |= ECHOCTL;
    tcsetattr(STDIN_FILENO, TCSANOW, &savedSettings);
    exit(0);
  }
}
