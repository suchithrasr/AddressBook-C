# ============================================================
# Makefile — Address Book Management System
# Author : Suchithra S
# ============================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -g
TARGET  = addressbook
SRCS    = main.c contact.c file.c
OBJS    = $(SRCS:.c=.o)

# Default target: build the executable
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Pattern rule: compile each .c to .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Remove compiled files
clean:
	rm -f $(OBJS) $(TARGET)

# Rebuild from scratch
rebuild: clean all

# Run the program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean rebuild run