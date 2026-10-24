#pragma once
#include "file.hpp"
#include "varya/sa.hpp"
#include <vector>

struct Scheduled_operation {
    int machine;
    int start;
    int end;
};

struct Schedule {
    std::vector<std::vector<Scheduled_operation>> jobs;
    int makespan = 0;

    void calculate_makespan();

    // Create an empty schedule for the given data
    Schedule(const Data& data);

    // Check whether the schedule is valid
    bool is_valid(const Data& data) const;

    // Print the schedule to standard output
    void print_results() const;

    void get_solution(const Solution& solution, const Data& data);
};
