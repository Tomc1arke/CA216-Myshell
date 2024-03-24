#define MAX_ARGS 64

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "myshell.h"
#include <dirent.h>

// These are the necessary header files

extern char **environ;

void init_shell() {
   // No specification
   // This could be used for initialization but i havent used it
}

void display_prompt() {
   // This function diplayes the prompt using ">"
   char cwd[MAX_PROMPT];
   if (getcwd(cwd, sizeof(cwd)) != NULL) {
      printf("%s> ", cwd);
   } else {
      perror("getcwd");
   }
}

void dir_command() {
   DIR *directory;
   struct dirent *entry;

   // Open the current directory
   directory = opendir(".");
   if (directory == NULL) {
      perror("opendir");
      return;
   }

   // Read directory entries and print them
   while ((entry = readdir(directory)) != NULL) {
      printf("%s\n", entry->d_name);
   }

   // Close the directory
   closedir(directory);
}

void environ_command() {
   // Iterate through the environment strings and print them
   for (char **env = environ; *env != NULL; env++) {
   printf("%s\n", *env);
   }
}

void echo_command(char *text) {
   // This function is the echo command and prints out the user input
   printf("%s\n", text);
}

void help_command() {
   // This is the help command. Displays a message when invoked
   //printf("This is Toms help message.\n");
   // Open the user manual file for reading
   FILE *file = fopen("../manual/readme", "r");
   if (file == NULL) {
      printf("Error: Failed to open user manual file.\n");
      return;
   }

   // Read and print the content of the user manual
   int c;
   while ((c = fgetc(file)) != EOF) {
      putchar(c);
   }

   // Close the file
   fclose(file);
}

void pause_command() {
   // The pause command when inputted displays the statement below.
   printf("Press Enter to resume...\n");
   getchar();
}

void process_input(char *input) {
   // This remove any trailing newline characters
   input[strcspn(input, "\n")] = '\0';

   // Tokenize input, takes the input string into seperate arguments.
   char *args[MAX_ARGS];
   char *token = strtok(input, " ");
   int argc = 0;
   while (token != NULL && argc < MAX_ARGS - 1) {
      args[argc++] = token;
      token = strtok(NULL, " ");
   }
   args[argc] = NULL;

   // Checks for internal commands
   if (strcmp(args[0], "cd") == 0) {
      if (argc == 1) {
         // No argument provided, change to home directory
         chdir(getenv("HOME"));
      } else {
         // Change directory to the specified path
         chdir(args[1]);
      }
   // These else if statements use strcmp to see what the user wants
   // and based of the command envokes the specified function for it
   } else if (strcmp(args[0], "clr") == 0) {
      system("clear");
   } else if (strcmp(args[0], "dir") == 0) {
      dir_command();
   } else if (strcmp(args[0], "environ") == 0) {
      environ_command();
   } else if (strcmp(args[0], "echo") == 0) {
      if (argc > 1) {
         echo_command(args[1]);
      } else {
         printf("Usage: echo <text>\n");
      }
   } else if (strcmp(args[0], "help") == 0) {
      help_command();
   } else if (strcmp(args[0], "pause") == 0) {
      pause_command();
   } else if (strcmp(args[0], "quit") == 0) {
      exit(EXIT_SUCCESS);
   } else {
      // External command
      pid_t pid = fork();
      if (pid == -1) {
      perror("fork");
      } else if (pid == 0) {
         // Child process
         execvp(args[0], args);
         perror("execvp");
         exit(EXIT_FAILURE);
      } else {
         // Parent process
         int status;
         waitpid(pid, &status, 0);
      }
   }
}

int main(int argc, char *argv[]) {
   char prompt[MAX_PROMPT];
   char input[MAX_INPUT];

   // Initialize shell environment
   init_shell();

   // Check if in batch mode
   // Not fully sure if this works
   if (argc == 2) {
   FILE *batchfile = fopen(argv[1], "r");
      if (batchfile == NULL) {
         perror("fopen");
         exit(EXIT_FAILURE);
      }

      // Read the commands from batch file
      while (fgets(input, MAX_INPUT, batchfile)) {
         process_input(input);
      }

      fclose(batchfile);
   } else {
      // Interactive mode
      while (1) {
         // Display prompt
         display_prompt(prompt);
         // Read command from stdin
         if (fgets(input, MAX_INPUT, stdin) == NULL) {
            break; // EOF encountered
         }
         // Process input
         process_input(input);
      }
   }
   return 0;
}
