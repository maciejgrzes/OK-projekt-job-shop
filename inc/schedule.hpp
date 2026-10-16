#pragma once
#include "file.hpp"
#include <vector>

struct Scheduled_operation {
    int machine;
    int start;
    int end;
};

struct Schedule {
    std::vector<std::vector<Scheduled_operation>> jobs;
    int makespan;

    void calculate_makespan();

    // Constructor that imports the data read from the file
    Schedule(const Data& data); 
};
