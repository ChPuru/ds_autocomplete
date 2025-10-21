# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -g -Wall -Iinclude

# Directories
SRCDIR = src
INCDIR = include
BUILDDIR = build
TARGET = bin/autocomplete.exe

# Find all .cpp files in the source directory
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
# Replace the .cpp extension with .o and put them in the build directory
OBJECTS = $(patsubst $(SRCDIR)/%.cpp, $(BUILDDIR)/%.o, $(SOURCES))

# Default target: build the executable
all: $(TARGET)

# Rule to link the executable
$(TARGET): $(OBJECTS)
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) -o $@ $^

# Rule to compile a .cpp file into a .o file
$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Target to run the program
run: all
	./$(TARGET)

# Target to clean up the build files
clean:
	@rm -rf $(BUILDDIR) bin

# Phony targets are not actual files
.PHONY: all run clean