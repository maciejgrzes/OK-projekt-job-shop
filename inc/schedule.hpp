#pragma once
#include "file.hpp"
#include <vector>

struct Scheduled_operation {
    long long machine;
    long long start;
    long long end;
};

struct Schedule {
    std::vector<std::vector<Scheduled_operation>> jobs;
    long long makespan = 0;

    void calculate_makespan();

    Schedule() = default;

    // Create an empty schedule for the given data
    Schedule(const Data& data);

    // Check whether the schedule is valid
    bool is_valid(const Data& data) const;

    // Print the schedule to standard output
    void print_results() const;

    // Build a schedule from an array of job id's
    void get_solution(const std::vector<long long>& seq, const Data& data);
};
