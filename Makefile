CXX = g++
CXXFLAGS = -Wall -Wextra -O3

TARGET = main

SRCS = main.cpp inc/file.cpp inc/schedule.cpp inc/varya/greedy.cpp inc/varya/sa.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET) 
	./$(TARGET) --help

clean:
	rm $(TARGET)
