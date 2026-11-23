#include "greedy.hpp"
#include "../file.hpp"
#include "../schedule.hpp"
#include <cstdlib>
#include <vector>
#include <queue>
#include <algorithm>
#include <iostream>

using namespace std;

Schedule greedy(const Data& data, std::vector<long long>* sequence_out) {
    const int num_jobs = data.jobs;
    const int num_machines = data.machines;

    if (num_jobs == 0 || num_machines == 0) {
        std::cerr << "No data to process!\n";
        std::exit(1);
    }

    Schedule schedule(data);
    schedule.jobs.assign(num_jobs, std::vector<Scheduled_operation>(num_machines));

    long long max_machine_id = 0;
    std::priority_queue<std::pair<int, int>> pq;
    for (int j = 0; j < num_jobs; j++) {
        long long total = 0;
        for (long long op = 0; op < num_machines; op++) {
            max_machine_id = std::max(max_machine_id, data.machine_time[j][op].first);
            total += data.machine_time[j][op].second;
        }
        pq.push({ total, j });
    }

    std::vector<long long> machine_ready(max_machine_id + 1, 0);
    std::vector<long long> job_ready(num_jobs, 0);
    std::vector<long long> next_op(num_jobs, 0);

    if (sequence_out) {
        sequence_out->clear();
        sequence_out->reserve(num_jobs * num_machines);
    }

    while (!pq.empty()) {
        auto [remaining, job] = pq.top();
        pq.pop();

        int op = next_op[job]++;
        auto [machine, duration] = data.machine_time[job][op];

        long long start = std::max(machine_ready[machine], job_ready[job]);
        long long end = start + duration;
        schedule.jobs[job][op] = { machine, start, end };
        machine_ready[machine] = job_ready[job] = end;

        if (sequence_out) sequence_out->push_back(job);
        if (next_op[job] < num_machines)
            pq.push({ remaining - duration, job });
    }

    schedule.calculate_makespan();
    return schedule;
}
