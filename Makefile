CXX = g++
CXXFLAGS = -Wall -Wextra

TARGET = main

SRCS = main.cpp inc/file.cpp inc/job_shop.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET) 
	./$(TARGET)
