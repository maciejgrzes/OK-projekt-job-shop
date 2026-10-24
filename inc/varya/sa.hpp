#pragma once
#include "../file.hpp"
#include <vector>

struct Solution {
    std::vector<int> sequence;
    int makespan = 0;
    std::vector<std::vector<int>> start_times;
};

Solution simulated_annealing(const Data& data);
