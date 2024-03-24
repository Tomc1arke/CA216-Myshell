# Tom Clarke, 22388923 - Operating Systems Project 1
# ca216/myshell

CC = gcc
CFLAGS = -Wall -Wextra

# This defines the targets and dependencies
all: myshell

# This is the target to build the myshell executable
myshell: myshell.o utility.o
	$(CC) $(CFLAGS) -o myshell myshell.o utility.o

# These are dependancy rules
myshell.o: myshell.c myshell.h
	$(CC) $(CFLAGS) -c myshell.c

utility.o: utility.c myshell.h
	$(CC) $(CFLAGS) -c utility.c

clean:
	rm -f *.o myshell
