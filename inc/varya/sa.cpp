#include "../file.hpp"
#include "greedy.hpp"
#include "sa.hpp"
#include <vector>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <random>
#include <iostream>

using namespace std;

long long evaluate(const vector<long long>& sequence, const Data& data, long long max_machine_id) {
    static vector<long long> op_counter, machine_ready_time, job_ready_time;
    op_counter.assign(data.jobs, 0);
    machine_ready_time.assign(max_machine_id + 1, 0);
    job_ready_time.assign(data.jobs, 0);

    long long makespan = 0;
    for (long long job_id : sequence) {
        long long op = op_counter[job_id]++;

        long long machine = data.machine_time[job_id][op].first;
        long long duration = data.machine_time[job_id][op].second;

        long long start_time = max(machine_ready_time[machine], job_ready_time[job_id]);
        long long finish_time = start_time + duration;

        machine_ready_time[machine] = finish_time;
        job_ready_time[job_id] = finish_time;
        makespan = max(makespan, finish_time);
    }
    return makespan;
}

Schedule simulated_annealing(const Data& data, double time_limit_s) {
    auto start_clock = chrono::steady_clock::now();

    // start from greedy
    vector<long long> current_seq;
    Schedule greedy_schedule = greedy(data, &current_seq);


    long long max_machine_id = 0;
    for (long long j = 0; j < data.jobs; j++)
        for (long long op = 0; op < data.machines; op++)
            max_machine_id = max(max_machine_id, data.machine_time[j][op].first);


    long long current_mk = greedy_schedule.makespan;
    vector<long long> best_seq = current_seq;
    long long best_mk = current_mk;

    // temperature
    double clamped_time = clamp(time_limit_s, 1.0, 300.0);

    double ratio = (sqrt(clamped_time) - 1.0) / (sqrt(300.0) - 1.0);
    double start_temperature = 1.0 + 29.0 * ratio;

    double min_temperature = 0.01;
    double temperature = start_temperature;

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<long long> dis(0, current_seq.size() - 1);
    uniform_real_distribution<double> real_dis(0.0, 1.0);

    // SA
    long long iter = 0;
    while (true) {
        // temperature follows the clock, so the whole time limit is used
        if ((iter++ % 16) == 0) {
            double frac = chrono::duration<double>(chrono::steady_clock::now() - start_clock).count() / time_limit_s;
            if (frac >= 1.0) break;
            temperature = start_temperature * pow(min_temperature / start_temperature, frac);
        }

        // neighbour: swap in place, undo if rejected (no copying)
        long long idx1 = dis(gen);
        long long idx2 = dis(gen);
        if (current_seq[idx1] == current_seq[idx2]) continue;

        swap(current_seq[idx1], current_seq[idx2]);
        long long new_mk = evaluate(current_seq, data, max_machine_id);
        long long delta = new_mk - current_mk;

        if (delta < 0 || real_dis(gen) < exp(-delta / temperature)) {
            current_mk = new_mk;

            if (current_mk < best_mk) {
                best_mk = current_mk;
                best_seq = current_seq;
            }
        } else {
            swap(current_seq[idx1], current_seq[idx2]);
        }
        cout << best_mk << '\n';
    }

    if (best_mk >= greedy_schedule.makespan) return greedy_schedule;

    Schedule schedule(data);
    schedule.get_solution(best_seq, data);
    return schedule;
}
