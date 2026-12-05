# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall

# Source files
SRCS = main.c team.c teamlist.c match.c matchlist.c

# Object files
OBJS = $(SRCS:.c=.o)

# Executable name
TARGET = campeonato

# Phony targets
.PHONY: all compile run clean

.DEFAULT_GOAL := all

# Default target (compile and run)
all: compile run

# Explicit compile target (produces the target program)
compile: $(TARGET)

# Run the executable
run: $(TARGET)
	./$(TARGET)

# Clean up
clean:
	rm -f $(OBJS) $(TARGET)

# Recompile objects when any header changes
$(OBJS): $(wildcard *.h)

# Compile source files into object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Link object files to create the executable
$(TARGET): $(OBJS) 
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
