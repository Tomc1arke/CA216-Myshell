# Tom Clarke, 22388923 - Operating Systems Project 1
# ca216/myshell

CC = gcc
CFLAGS = -Wall -Wextra

SRCS = myshell.c utility.c
OBJS = $(SRCS:.c=.o)
TARGET = myshell

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET)
