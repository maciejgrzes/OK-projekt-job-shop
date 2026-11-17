#pragma once
#include "../file.hpp"
#include "../schedule.hpp"

Schedule greedy(const Data& data, std::vector<int>* sequence_out = nullptr);
