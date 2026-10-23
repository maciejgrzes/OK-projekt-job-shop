#include "greedy.hpp"
#include "file.hpp"
#include <vector>
#include <algorithm>
#include <iostream>
#include <chrono>

using namespace std;

void greedy(const Data& data) {
    auto start_clock = chrono::high_resolution_clock::now();

    int num_jobs = data.jobs;
    int num_machines = data.machines;

    if(num_jobs == 0 || num_machines == 0) {
        cerr << "No data to process!\n";
        return;
    }

    vector<int> next_op(num_jobs, 0);

    int max_machine_id = 0;
    for (int j = 0; j < num_jobs; j++) {
        for (int op = 0; op < num_machines; op++) {
            max_machine_id = max(max_machine_id, data.machine_time[j][op].first);
        }
    }

    vector<int> machine_ready_time(max_machine_id + 1, 0);
    vector<int> job_ready_time(num_jobs, 0);
    vector<vector<int>> start_times(num_jobs, vector<int>(num_machines, 0));

    int total_operations = num_jobs * num_machines;
    int scheduled_operations = 0;


    while (scheduled_operations < total_operations){
        int chosen_job = -1;
        int best_metric = 1e9; //for priority

        for (int j = 0; j < num_jobs; j++) {
            if (next_op[j] < num_machines) {
                int machine = data.machine_time[j][next_op[j]].first;
                int duration = data.machine_time[j][next_op[j]].second;

                //priority rule SPT
                if (duration < best_metric) {
                    best_metric = duration;
                    chosen_job = j;
                }
            }
        }

        if (chosen_job == -1) break;

        int op = next_op[chosen_job];
        int machine = data.machine_time[chosen_job][op].first;
        int duration = data.machine_time[chosen_job][op].second;

        //earliest possible start time
        int start_time = max(machine_ready_time[machine], job_ready_time[chosen_job]);
        int finish_time = start_time + duration;

        start_times[chosen_job][op] = start_time;

        //updating machine availability
        machine_ready_time[machine] = finish_time;
        job_ready_time[chosen_job] = finish_time;
        next_op[chosen_job]++;
        scheduled_operations++;
    }

    auto stop_clock = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsed = stop_clock - start_clock;

    int makespan = 0;
    for (int j = 0; j < num_jobs; j++) {
        makespan = max(makespan, job_ready_time[j]);
    }

    cout << makespan << "\n";

    for (int j = 0; j < num_jobs; j++) {
        for (int op = 0; op < num_machines; op++) {
            cout << start_times[j][op] << (op == num_machines - 1 ? "" : " ");
        }
        cout << "\n";
    }

    cerr << "\n[INFO] Algorithm execution time: " << elapsed.count() << " ms\n";

}

