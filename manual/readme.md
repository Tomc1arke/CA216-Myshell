# myshell - A Simple Shell Implementation
This is Toms user manual
## Genereal description

myshell is a shell implementation that i wrote in C that provides basic shell functionalities such as executing commands, environment variable management, I/O redirection, and background execution.
It features a makefile and three source files: myshell.c, utility.c and myshell.h.

## Description of operation and commands

cd: This changes the working environment
- Usage: cd <directory>
- Example: cd Toms-documents

clr: This clears the screen.
- Usage: clr

dir: This list the contents of a directory.
- Usage: dir <directory>
- Example: dir myFolder

environ: Lists all the environment variables.
Usage: environ

echo: Displays a message on the screen.
Usage: echo <message>
Example: echo Hello, Tom!

help: Displays the user manual.
Usage: help

pause: Pauses the operation until Enter is pressed.
Usage: pause

quit: Exits the shell.
Usage: quit

# Environment concepts

This refers to the environment variables in the shell which will affect the behaviour
of programs executed in the shell. The environ command in this shell allows users to 
view the current environment variables.

# I/O Redirection

This shell supports input/output redirection, which essentially allows users to redirect
the standard input (stdin) and output streams of commands to or from files.
The redirection symbols <, >, and >> are used to specify the direction of the data flow.
 - <: Redirects standard input from a file.
 - >: Redirects standard output to a file, truncating the file if it exists.
 - >>: Redirects standard output to a file, appending to the file if it exists.

An example of this would be:
 - programname arg1 arg2 < inputfile > outputfile

# References
1. Robbins, A., & Beebe, N. (2005). Learning the bash Shell: Unix Shell Programming O'Reilly Media.
2. Robbins, A. (2002). Unix Power Tools. O'Reilly Media.
3. IEEE Explore (1978). Unix time-sharing system: the unix shell 
4. Marshall, A. (2019). Mastering Linux Shell Scripting: A practical guide to Linux command-line
5. Bach, M. J. (1986). The Design of the UNIX Operating System. Pearson Education.

## Usage

To compile the shell, simply run `make` in your terminal. Then running the command ./myshell.c should start the shell and you run
the diferent commands mentioned.

- Tom Clarke
- Student Number: 22388923
I acknowledge the DCU Academic Integrity Policy
