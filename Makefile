CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g -O0
TARGET = merkle
SRCS = main.c merkle.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c merkle.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET)

valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all test valgrind clean