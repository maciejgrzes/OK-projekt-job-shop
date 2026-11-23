#pragma once
#include "../file.hpp"
#include "../schedule.hpp"

Schedule greedy(const Data& data, std::vector<long long>* sequence_out = nullptr);
