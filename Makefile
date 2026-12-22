CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

TARGET = main
SOURCE = src/main.cpp
HEADER = include/DynamicArray.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCE) $(HEADER)
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
