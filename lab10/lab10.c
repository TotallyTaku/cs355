#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

// Straight ripped this from google ai to try to understand better
// How I can call these forks recursively inside one another. 


int main(int argc, char *argv[])
{
  pid_t pid1 = fork();

  if (pid1 < 0){
    perror("first fork() failed");
    exit(1);
  }
  else if (pid1 == 0){

    // Inside the FIRST child process
    printf("Child: PID = %d, Parent PID = %d\n", getpid(), getppid());

    // call fork() again to make a grandchild 
    pid_t pid2 = fork();

    if (pid2 < 0){
      perror("Second fork failed");
      exit(1);
    }
    else if (pid2 == 0){
      
      printf("Granchild PID = %d, Parent PID = %d\n", getpid(), getppid());
      exit(0); // exit grandchild so it doesnt run parent/child code below

    } else {

      // first child waits for its child (the grandchild) to finish
      wait(NULL);
      exit(0);
    }

  } else{
    // Inside the ORIGINAL parent process
    printf("Parent: PID = %d\n", getpid());
    wait(NULL);
  }

  return 0;
}

