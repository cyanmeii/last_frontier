# Makefile -- сборка одной командой: make
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
SRC      := $(wildcard src/*.cpp)
TARGET   := build/last_frontier

all: $(TARGET)

$(TARGET): $(SRC) $(wildcard include/*.hpp)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -rf build

.PHONY: all run clean
