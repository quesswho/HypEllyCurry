CXX := g++
TARGET := hypellycurry

CXXFLAGS := -std=c++17 -Wall -Wextra -O3
LDLIBS := -lflint -lmpfr -lgmp -lm

all: $(TARGET)

$(TARGET): main.o
	$(CXX) -o $@ $^ $(LDLIBS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) *.o

.PHONY: all clean
