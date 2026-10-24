CXX = g++
CXXFLAGS = -Wall -Wextra

TARGET = main

SRCS = main.cpp inc/file.cpp inc/job_shop.cpp inc/schedule.cpp inc/varya/greedy.cpp inc/varya/sa.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET) 
	./$(TARGET) -o -f ./orlib/yn1.txt -g
