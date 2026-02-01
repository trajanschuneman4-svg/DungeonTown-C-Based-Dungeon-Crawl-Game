CC = gcc
CFLAGS = -Wall -Wextra -g

# Object files
OBJS = dungeontown.o dungeontown-lib.o

# Output executable
TARGET = dungeontown

# Default rule
all: $(TARGET)

# Link object files into the final executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile main file
dungeontown.o: dungeontown.c dungeontown-lib.h
	$(CC) $(CFLAGS) -c dungeontown.c

# Compile library file
dungeontown-lib.o: dungeontown-lib.c dungeontown-lib.h
	$(CC) $(CFLAGS) -c dungeontown-lib.c

# Clean up
clean:
	rm -f $(OBJS) $(TARGET)
