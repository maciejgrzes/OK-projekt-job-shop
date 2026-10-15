#include "file.hpp"
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
using namespace std;

void Data::get_data_orlib(string file_name, int num_jobs) {
    ifstream file(file_name);

    if (!file) {
        cerr << "Could not open file\n";
        return;
    }

    string line;
    bool found = false;

    while (getline(file, line)) {
        // Check if this line contains the dimensions
        istringstream dimensions(line);

        if (dimensions >> jobs >> machines) {
            string extra;

            if (!(dimensions >> extra)) {
                found = true;
                break;
            }
        }
    }

    if (!found) {
        cerr << "Could not find instance dimensions\n";
        return;
    }

    //Limit to the N first tasks
    int file_jobs = jobs;
    if (num_jobs > 0 && num_jobs < file_jobs) {
        jobs = num_jobs;
    }

    map data(
        jobs, vector<pair<int, int>>(machines)
    );

    for (int j = 0; j < file_jobs; j++) {
        for (int op = 0; op < machines; op++) {
            int machine_id, time_val;
            if (!(file >> machine_id >> time_val)) {
                cerr << "Invalid or incomplete instance data\n";
                return;
            }

            //Save the data only for the first N tasks
            if (j < jobs) {
                data[j][op] = {machine_id, time_val};
            }
        }
    }

    machine_time = data;
}


void Data::get_data_taillard(string file_name, int num_jobs)
{
    ifstream file(file_name);

    if (!file)
    {
        cerr << "Could not open file\n";
        return;
    }

    string line;

    // Skip the descriptive header
    getline(file, line);

    int timeSeed, machineSeed;
    int upperBound, lowerBound;

    if (!(file >> jobs >> machines
               >> timeSeed >> machineSeed
               >> upperBound >> lowerBound))
    {
        cerr << "Could not read metadata\n";
        return;
    }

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

    if (section != "Times")
    {
        cerr << "Expected Times section\n";
        return;
    }

    for (int j = 0; j < file_jobs; j++)
    {
        for (int op = 0; op < machines; op++)
        {
            if (!(file >> times[j][op]))
            {
                cerr << "Failed to read processing times\n";
                return;
            }
        }
    }

    file >> section; // Machines

    if (section != "Machines")
    {
        cerr << "Expected Machines section\n";
        return;
    }

    for (int j = 0; j < file_jobs; j++)
    {
        for (int op = 0; op < machines; op++)
        {
            if (!(file >> machine[j][op]))
            {
                cerr << "Failed to read machine assignments\n";
                return;
            }
        }
    }

    machine_time.assign(
        jobs, vector<pair<int, int>>(machines)
    );

    for (int j = 0; j < jobs; j++)
    {
        for (int op = 0; op < machines; op++)
        {
            machine_time[j][op] = {
                machine[j][op],
                times[j][op]
            };
        }
    }
}
