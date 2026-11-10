CXX = g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -Wpedantic -O2
TARGET = cb_template
SOURCE = cb_template.cpp

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)
