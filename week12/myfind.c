#include <complex.h>
#include <dirent.h>
#include <errno.h>
#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

/** modifies the given char array by checking the enabled modes of the current
file / by facilitating struct stat* sb
*/
void modify_mode_string(struct stat *sb, char mode_str[]) {

  mode_str[0] = (sb->st_mode & S_IRUSR) ? 'r' : '-';
  mode_str[1] = (sb->st_mode & S_IWUSR) ? 'w' : '-';
  mode_str[2] = (sb->st_mode & S_IXUSR) ? 'x' : '-';

  mode_str[3] = (sb->st_mode & S_IRGRP) ? 'r' : '-';
  mode_str[4] = (sb->st_mode & S_IWGRP) ? 'w' : '-';
  mode_str[5] = (sb->st_mode & S_IXGRP) ? 'x' : '-';

  mode_str[6] = (sb->st_mode & S_IROTH) ? 'r' : '-';
  mode_str[7] = (sb->st_mode & S_IWOTH) ? 'w' : '-';
  mode_str[8] = (sb->st_mode & S_IXOTH) ? 'x' : '-';
  mode_str[9] = '\0';
}

int do_find(char *directory, char *target) {

  DIR *directoryStream;
  struct dirent *currentEntry;
  struct stat info;
  char fullPath[1024]; // if the path is more than 1024 characters I am done
  char mode_str[10];

  directoryStream = opendir(directory);

  if (directoryStream == NULL) {
    perror("opendir() failed");
    return -1;
  }

  // use stream to read from current directory
  while ((currentEntry = readdir(directoryStream)) != NULL) {

    char *name = currentEntry->d_name;

    // pass same directory and previous directory
    if ((name[0] == '.' && name[1] == '\0') ||
        (name[0] == '.' && name[1] == '.' && name[2] == '\0')) {

      continue;
    }

    // used to build a file path
    int i = 0;
    int j = 0;
    int tooLong = 0;

    // if the path is bigger than 1024 char we're cooked
    while (directory[j] != '\0' && i < 1024 - 1) {

      fullPath[i++] = directory[j++];
    }
    if (directory[j] != '\0') {
      tooLong = 1;
    }

    if (i < 1024 - 1) {
      fullPath[i++] = '/';
    } else {
      tooLong = 1;
    }

    // copy the file name

    j = 0;

    while (name[j] != '\0' && i < 1024 - 1) {
      fullPath[i++] = name[j++];
    }

    if (name[j] != '\0') {
      tooLong = 1;
    }

    fullPath[i] = '\0';

    if (tooLong) {
      printf("path is too long for myfind\n");
      continue;
    }

    if (lstat(fullPath, &info) == -1) {
      perror(fullPath);
      continue;
    }

    if ((strstr(currentEntry->d_name, target)) != NULL) {
      modify_mode_string(&info, mode_str);
      printf("%s %s\n", mode_str, fullPath);
    }

    if (S_ISDIR(info.st_mode)) {
      do_find(fullPath, target);
    }
  }

  if (closedir(directoryStream) == -1) {
    perror("closedir() error");
    return -1;
  }

  return 0;
}

int main(int argc, char *argv[]) {

  char *currentDirectory = "/home/kemy/";

  if (argc < 2) {
    printf("Usage: %s filename [start directory]\n", argv[0]);
    return EXIT_FAILURE;
  }
  do_find(currentDirectory, argv[1]);
  return EXIT_SUCCESS;
}
