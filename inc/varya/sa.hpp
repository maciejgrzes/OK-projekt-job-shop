#pragma once
#include "../file.hpp"
#include "../schedule.hpp"

Schedule simulated_annealing(const Data& data, double time_limit_s = 280.0);
