include config.mk

# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall

# Source files
SRCS = main.c team.c teamlist_$(IMPL).c

# Object files
OBJS = $(SRCS:.c=.o)

# Executable name
TARGET = team_ep

# Phony targets
.PHONY: all compile run clean FORCE

# Default target (compile and run)
all: compile run

# Explicit compile target (produces the target program)
compile: $(TARGET)

# Run the executable
run: $(TARGET)
	./$(TARGET)

# Clean up
clean:
	rm -f main.o team.o teamlist_dynvec.o teamlist_dlist.o $(TARGET)

# Compile source files into object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Link object files to create the executable
$(TARGET): $(OBJS) FORCE
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Garante a religacao quando IMPL muda no config.mk.
FORCE:
