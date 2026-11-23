#pragma once
#include <string>
#include <utility>
#include <vector>

// the first member of "pair" is the machine nubmer the second is processing time
typedef std::vector<std::vector<std::pair<long long, long long>>> map;

struct Data {
    long long jobs;
    long long machines;
    map machine_time;

    void get_data_orlib(std::string file_name, int num_jobs = 0);
    void get_data_taillard(std::string file_name, int num_jobs = 0);
};
