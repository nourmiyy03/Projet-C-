# Project name
TARGET = main

# Compiler and flags
CC = g++
CFLAGS = -Wall -std=c++11 -Iinclude -Isrc
LDFLAGS = -Llib -LC:/msys64/mingw64/lib -lraylib -lopengl32 -lgdi32 -lwinmm

# Source files
SRCS = $(wildcard src/*.cpp)
OBJS = $(SRCS:.cpp=.o)

# Default rule
all: $(TARGET)

# Link rule
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET).exe $(LDFLAGS)

# Compile rule
%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

# Clean rule
clean:
	powershell.exe -Command "Remove-Item -Path *.o, *.exe -ErrorAction SilentlyContinue"

# Phony targets
.PHONY: all clean