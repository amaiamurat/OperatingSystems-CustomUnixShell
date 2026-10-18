#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_COMMAND_LINE_LEN 1024
#define MAX_COMMAND_LINE_ARGS 128

// Store the curr directory for the shell prompt

char prompt[MAX_COMMAND_LINE_LEN];
char delimiters[] = " \t\r\n";

extern char **environ;

// Task 4: Prevent the shell from quitting when CTRL-C is hit
void sigint_handler(int sig){

  (void)sig;
  write(STDOUT_FILENO,"\n",1);

}

// Store the ID of the foreground process 

pid_t foreground_pid = -1;

// Integrate 10-sec timeout

void timeout_handler(int sig){

  (void)sig;

  if (foreground_pid > 0){
    kill(foreground_pid, SIGKILL);
  }
}

int main() {

  signal(SIGALRM, timeout_handler);
  signal(SIGINT, sigint_handler);
  // Access the env variables inherited by the shell
   
  char command_line[MAX_COMMAND_LINE_LEN];
  char *arguments[MAX_COMMAND_LINE_ARGS];
      	
  // 0. Modify the prompt to print the current working directory

  while (true) {

    // getcwd() retrieves the dir that the shell is currently in

    if(getcwd(prompt, sizeof(prompt)) != NULL){

      printf("%s>", prompt);
      
    } else {

      perror("getcwd");
      printf("> ");

    }

    fflush(stdout);

    // Read input from stdin and store it in the cmd line

    if (fgets(command_line, MAX_COMMAND_LINE_LEN, stdin) == NULL){

      if (feof(stdin)){

        printf("\n");
        fflush(stdout);
        fflush(stderr);
        return 0;

      }
      
      perror("fgets");
      continue;

    }			  
			
    command_line[strcspn(command_line, "\n")] = '\0';

    // 1. Tokenize the command line input (split it on whitespace)

    int argc = 0;
    char *token = strtok(command_line, delimiters);

    while (token != NULL && argc < MAX_COMMAND_LINE_ARGS -1){

      if (token[0] == '$'){

        // getenv() retrieves the val of the named vars

        char *value = getenv(token + 1);

        // Ignore vars that aren't defined
        if (value != NULL){

          arguments[argc] = value;
          argc++; 
        }
      } else{

        arguments[argc] = token;
        argc++;
      }

      token = strtok(NULL, delimiters);

    }

    // execvp() requires the arg array to end in NULL
    arguments[argc] = NULL;

    // Skips empty input
    if (argc == 0){
      continue;
    }
      
    // 2. Implement Built-In Commands

    // exit terminates the shell without creating a child process

    if (strcmp(arguments[0], "exit") == 0){
      break;
    }

    // pwd prints the curr working dir

    else if (strcmp(arguments[0], "pwd") == 0){

      char cwd[MAX_COMMAND_LINE_LEN];

      if (getcwd(cwd, sizeof(cwd)) != NULL){
        printf("%s\n", cwd);
      } else {
        perror("pwd");
      }
    }

    // cd changes the shell's current dir

    else if (strcmp(arguments[0], "cd") == 0){

      char *directory = arguments[1];

      // Use the HOME env variable if no dir is given 

      if (directory == NULL){
        directory = getenv("HOME");
      }

      if (directory == NULL || chdir(directory) !=0){
        perror("cd");
      }
    }

    // echo prints cmd args seperated by spaces
    
    else if (strcmp(arguments[0], "echo") == 0){

      for (int i = 1; i < argc; i++){

        if (i > 1){
          printf(" ");
        }
        printf("%s", arguments[i]);
      }
      printf("\n");
    }

    // env prints all env variables of a specific value
    // environ contains NAME = VALUE str and ends with a NULL pointer

    else if (strcmp(arguments[0], "env") == 0){

      if (arguments[1] != NULL){
        char *value = getenv(arguments[1]);

        if (value != NULL){
          printf("%s\n", value);
        }

      } else{ 

        for (char **env = environ; *env != NULL; env++){
          printf("%s\n", *env);
        }
      }
    }

    // setenv sets or overwrites an env variable
    // Third param, 1, enables overwriting existing values

    else if (strcmp(arguments[0], "setenv") == 0){

      if (arguments[1] == NULL){
        fprintf(stderr, "Usage: setenv NAME=VALUE\n");
      } else {

        char *equals = strchr(arguments[1], '=');

        if (equals == NULL || equals == arguments[1]){
          fprintf(stderr, "Usage: setenv NAME=VALUE\n");
        } else{

          // Seperate the var name from its value

          *equals = '\0';

          if (setenv(arguments[1], equals + 1, 1) != 0){
            perror("setenv");
          }

        }
      }
    }
      
    // 3. Create a child process which will execute the command line input

    else {

      bool background = false;

      if (argc > 1 && strcmp(arguments[argc - 1], "&") == 0){

        background = true;
        arguments[argc - 1] = NULL;
      }

      pid_t pid = fork();

      // Report an error if the child process cannot be created

      if (pid < 0){
        perror("fork");
      } else if (pid == 0){
        
        // Replace the child process with the requested program
        // execvp() searches the PATH env variable

        execvp(arguments[0], arguments);

        // If execvp() fails, execute:
        perror("execvp() failed");
        fprintf(stderr, "An error occurred.\n");
        exit(EXIT_FAILURE);


      } else{

          // 4. The parent process should wait for the child to complete unless its a background process
          if (!background){

            foreground_pid = pid;
            alarm(10);
            waitpid(pid, NULL, 0);
            alarm(0);
            foreground_pid = -1;

          }
      }
    }
        
      
        // Hints (put these into Google):
        // man fork
        // man execvp
        // man wait
        // man strtok
        // man environ
        // man signals
        
        // Extra Credit
        // man dup2
        // man open
        // man pipes
  }
    // This should never be reached.
    return -1;
}