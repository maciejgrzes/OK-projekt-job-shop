#include "file.hpp"
#include "sa.hpp"
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <chrono>
#include <iostream>
#include <random>

using namespace std;

Solution create_sequence(const Data& data) {
    Solution sol;
    sol.sequence.reserve(data.jobs * data.machines);

    for (int j = 0; j < data.jobs; j++) {
        for (int op = 0; op < data.machines; op++) {
            sol.sequence.push_back(j);
        }
    }
    return sol;
}

//decoder
void evaluate(Solution& sol, const Data& data) {
    int num_jobs = data.jobs;
    int num_machines = data.machines;

    sol.start_times.assign(num_jobs, vector<int>(num_machines, 0));

    vector<int> op_counter(num_jobs, 0);

    //looking for max id
    int max_machine_id = 0;
    for (int j = 0; j < num_jobs; j++) {
        for (int op = 0; op < num_machines; op++) {
            max_machine_id = max(max_machine_id, data.machine_time[j][op].first);
        }
    }

    vector<int> machine_ready_time(max_machine_id + 1, 0);
    vector<int> job_ready_time(num_jobs, 0);

    for (int job_id : sol.sequence) {
        int op = op_counter[job_id];

        int machine = data.machine_time[job_id][op].first;
        int duration = data.machine_time[job_id][op].second;

        int start_time = max(machine_ready_time[machine], job_ready_time[job_id]);
        int finish_time = start_time + duration;

        sol.start_times[job_id][op] = start_time;
        machine_ready_time[machine] = finish_time;
        job_ready_time[job_id] = finish_time;

        op_counter[job_id]++;
    }

    sol.makespan = 0;
    for (int j = 0; j < num_jobs; j++) {
        sol.makespan = max(sol.makespan, job_ready_time[j]);
    }
}



void simulated_annealing(const Data& data){
    auto start_clock = chrono::high_resolution_clock::now();

    //podkluczic greedy!!!!!
    Solution current_sol;
    for (int j = 0; j < data.jobs; j++) {
        for (int op = 0; op < data.machines; op++) {
            current_sol.sequence.push_back(j);
        }
    }

    evaluate(current_sol, data);
    Solution best_sol = current_sol;

    //initial temperature
    double temperature = 1000.0;
    double cooling_rate = 0.995;
    double min_temperature = 1e-3;

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, current_sol.sequence.size() -1);
    uniform_int_distribution<> real_dis(0.0, 1.0);

    //SA
    while(temperature > min_temperature){

        //neighbours
        Solution neighbour = current_sol;
        int idx1 = dis(gen);
        int idx2 = dis(gen);
        while (idx1 == idx2) {
            idx2 = dis(gen);
        }
        swap(neighbour.sequence[idx1], neighbour.sequence[idx2]);

        evaluate(neighbour, data);

        int delta = neighbour.makespan - current_sol.makespan;

        if (delta < 0 || real_dis(gen) < exp(-delta / temperature)) {
            current_sol = neighbour;

            //the best solution
            if (current_sol.makespan < best_sol.makespan) {
                best_sol = current_sol;
            }
        }

        //temperature drop :)
        temperature *= cooling_rate;
    }

    auto stop_clock = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsed = stop_clock - start_clock;

    //results
    cout << best_sol.makespan << "\n";

    for (int j = 0; j < data.jobs; j++) {
        for (int op = 0; op < data.machines; op++) {
            cout << best_sol.start_time[j][op] << (op == data.machines - 1 ? "" : " ");
        }
        cout << "\n";
    }
    cout << "\n[INFO] The best Makespan (SA): " << best_sol.makespan << "\n";
    cout << "[INFO] The duration of the SA: " << elapsed.count() << " ms\n";
}