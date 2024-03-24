#ifndef MYSHELL_H
#define MYSHELL_H

#define MAX_PROMPT 8192
#define MAX_INPUT 1024
#define MAX_PATH 4096
#define MAX_ENV 4096
#define PROMPT_SYMBOL "==>"
#define SHELL_PATH "/myshell"

// Function prototypes
void init_shell();
void display_prompt();
void process_input(char *input);

#endif /* MYSHELL_H */
