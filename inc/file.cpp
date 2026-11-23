#include "file.hpp"
#include <fstream>
#include <string>
#include <iostream>
using namespace std;

void Data::get_data_orlib(string file_name, int num_jobs) {
    ifstream file(file_name);

    if (!file) {
        cerr << "Could not open file\n";
        return;
    }

    if (!(file >> jobs >> machines)) {
        cerr << "Could not read metadata\n";
        return;
    }

    // Limit to the N first tasks
    int file_jobs = jobs;
    if (num_jobs > 0 && num_jobs < file_jobs) {
        jobs = num_jobs;
    }

    machine_time.assign(
        jobs, vector<pair<long long, long long>>(machines)
    );

    for (int j = 0; j < jobs; j++) {
        for (int op = 0; op < machines; op++) {
            int machine_id, time_val;
            if (!(file >> machine_id >> time_val)) {
                cerr << "Invalid or incomplete instance data\n";
                return;
            }

            machine_time[j][op] = {machine_id, time_val};
        }
    }
}


void Data::get_data_taillard(string file_name, int num_jobs) {
    ifstream file(file_name);

    if (!file) {
        cerr << "Could not open file\n";
        return;
    }

    if (!(file >> jobs >> machines)) {
        cerr << "Could not read metadata\n";
        return;
    }

    string line;
    getline(file >> ws, line);

    int file_jobs = jobs;
    if (num_jobs > 0 && num_jobs < file_jobs){
        jobs = num_jobs; //Limit 
    }

    vector<vector<int>> times(
        jobs, vector<int>(machines)
    );

    vector<vector<int>> machine(
        jobs, vector<int>(machines)
    );

    string section;
    file >> section; // Times

    if (section != "Times") {
        cerr << "Expected Times section, got: " << section << "\n";
        return;
    }

    for (int j = 0; j < jobs; j++) {
        for (int op = 0; op < machines; op++) {
            if (!(file >> times[j][op])) {
                cerr << "Failed to read processing times\n";
                return;
            }
        }
        getline(file, line); // consume the rest of this row
    }

    // Skip remaining jobs if  we dont need to process them
    for (int i = jobs; i < file_jobs; i++)
        getline(file, line);


    file >> section; // Machines

    if (section != "Machines") {
        cerr << "Expected Machines section, got: " << section << "\n";
        return;
    }

    for (int j = 0; j < jobs; j++) {
        for (int op = 0; op < machines; op++) {
            if (!(file >> machine[j][op])) {
                cerr << "Failed to read machine assignments\n";
                return;
            }
        }
    }


    // Change the data format to match the orlib format 
    // so that both data sets can go into the same data structure
    machine_time.assign(
        jobs, vector<pair<long long, long long>>(machines)
    );

    for (int j = 0; j < jobs; j++) {
        for (int op = 0; op < machines; op++) {
            machine_time[j][op] = {
                machine[j][op],
                times[j][op]
            };
        }
    }
}
