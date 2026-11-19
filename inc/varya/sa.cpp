#include "../file.hpp"
#include "greedy.hpp"
#include "sa.hpp"
#include <vector>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <random>

using namespace std;

int evaluate(const vector<int>& sequence, const Data& data, int max_machine_id) {
    vector<int> op_counter(data.jobs, 0);
    vector<int> machine_ready_time(max_machine_id + 1, 0);
    vector<int> job_ready_time(data.jobs, 0);

    int makespan = 0;
    for (int job_id : sequence) {
        int op = op_counter[job_id]++;

        int machine = data.machine_time[job_id][op].first;
        int duration = data.machine_time[job_id][op].second;

        int start_time = max(machine_ready_time[machine], job_ready_time[job_id]);
        int finish_time = start_time + duration;

        machine_ready_time[machine] = finish_time;
        job_ready_time[job_id] = finish_time;
        makespan = max(makespan, finish_time);
    }
    return makespan;
}

Schedule simulated_annealing(const Data& data, double time_limit_s) {
    auto start_clock = chrono::steady_clock::now();

    // start from greedy
    vector<int> current_seq;
    Schedule greedy_schedule = greedy(data, &current_seq);

    int max_machine_id = 0;
    for (int j = 0; j < data.jobs; j++)
        for (int op = 0; op < data.machines; op++)
            max_machine_id = max(max_machine_id, data.machine_time[j][op].first);

    int current_mk = greedy_schedule.makespan;
    vector<int> best_seq = current_seq;
    int best_mk = current_mk;

    // temperature
    double start_temperature = 30.0;
    double min_temperature = 0.5;
    double temperature = start_temperature;

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, current_seq.size() - 1);
    uniform_real_distribution<double> real_dis(0.0, 1.0);

    // SA
    long long iter = 0;
    while (true) {
        // temperature follows the clock, so the whole time limit is used
        if ((iter++ & 255) == 0) {
            double frac = chrono::duration<double>(chrono::steady_clock::now() - start_clock).count() / time_limit_s;
            if (frac >= 1.0) break;
            temperature = start_temperature * pow(min_temperature / start_temperature, frac);
        }

        // neighbour: swap in place, undo if rejected (no copying)
        int idx1 = dis(gen);
        int idx2 = dis(gen);
        if (current_seq[idx1] == current_seq[idx2]) continue;

        swap(current_seq[idx1], current_seq[idx2]);
        int new_mk = evaluate(current_seq, data, max_machine_id);
        int delta = new_mk - current_mk;

        if (delta < 0 || real_dis(gen) < exp(-delta / temperature)) {
            current_mk = new_mk;

            if (current_mk < best_mk) {
                best_mk = current_mk;
                best_seq = current_seq;
            }
        } else {
            swap(current_seq[idx1], current_seq[idx2]);
        }
    }

    if (best_mk >= greedy_schedule.makespan) return greedy_schedule;

    Schedule schedule(data);
    schedule.get_solution(best_seq, data);
    return schedule;
}
