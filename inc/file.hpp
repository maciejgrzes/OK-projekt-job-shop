#pragma once
#include <string>
#include <utility>
#include <vector>

typedef std::vector<std::vector<std::pair<int, int>>> map;

struct Data {
    int jobs;
    int machines;
    map machine_time;

    void get_data_orlib(std::string file_name, int num_jobs = 0);
    void get_data_taillard(std::string file_name, int num_jobs = 0);
};
