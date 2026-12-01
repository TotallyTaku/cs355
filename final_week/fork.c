#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>


int main(int argc, char *argv[])
{

  printf("calling fork()!\n");
  
  pid_t pid = fork();

  if (pid == 0){

    // CHILD PROCESS 

    execl("/bin/echo", "echo", "Hello from child process!", NULL);
    perror("execl() failed");
    _exit(1);
  } else {
    
    // PARENT PROCESS 
    wait(NULL);
    printf("Child finished!\n");
  
  }
  return 0;
}
