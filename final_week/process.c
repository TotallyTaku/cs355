#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>


int main(int argc, char *argv[])
{
  
  
  // Executing ls 
  printf("Executing ls next...\n");

  char* arguments[] = {"ls", "-l", NULL};


  // IF THIS EXECUTES SUCCESSFULLY The rest of the program is ignored
  execvp(argv[1], arguments);


  // we only get here if execvp failes. 
  perror("execvp() failed");
  return -1;


  return EXIT_SUCCESS;
}

