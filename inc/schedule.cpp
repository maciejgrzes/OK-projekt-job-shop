#include "schedule.hpp"
#include <algorithm>
#include <iostream>
using namespace std;


void Schedule::calculate_makespan() {
    makespan = 0;

    for (const auto& job : jobs) {
        for (const auto& op : job) {
            makespan = max(makespan, op.end);
        }
    }
}

Schedule::Schedule(const Data& data) {
    jobs.resize(data.jobs);

    for (int j = 0; j < data.jobs; j++) {
        jobs[j].resize(data.machines);

        for (int op = 0; op < data.machines; op++) {
            jobs[j][op] = {
                data.machine_time[j][op].first,
                0,
                0
            };
        }
    }
}


bool Schedule::is_valid(const Data& data) const {
    if (jobs.size() != static_cast<size_t>(data.jobs)) {
        return false;
    }

    for (int j = 0; j < data.jobs; j++) {
        // Every job must contain the expected number of operations
        if (jobs[j].size() != static_cast<size_t>(data.machines)) {
            return false;
        }

        for (int op = 0; op < data.machines; op++) {
            const auto& current = jobs[j][op];

            if (current.machine != data.machine_time[j][op].first) {
                return false;
            }

            if (current.start < 0 || current.end < current.start) {
                return false;
            }

            // Check that the operation's duration matches the input data
            int duration = data.machine_time[j][op].second;

            if (current.end - current.start != duration) {
                return false;
            }

            // Operations within a job must follow their original order.
            // An operation cannot start before the previous one finishes.
            if (op > 0 && current.start < jobs[j][op - 1].end) {
                return false;
            }
        }
    }

    // Check that no two operations overlap while using the same machine.
    for (int j1 = 0; j1 < data.jobs; j1++) {
        for (int op1 = 0; op1 < data.machines; op1++) {
            const auto& a = jobs[j1][op1];

            for (int j2 = j1; j2 < data.jobs; j2++) {
                int start_op = 0;

                if (j1 == j2) {
                    start_op = op1 + 1;
                }

                for (int op2 = start_op; op2 < data.machines; op2++) {
                    const auto& b = jobs[j2][op2];

                    // Operations conflict if they use the same machine
                    // and their execution intervals overlap.
                    if (a.machine == b.machine &&
                        a.start < b.end &&
                        b.start < a.end) {
                        return false;
                    }
                }
            }
        }
    }

    return true;
}

void Schedule::print_results() const {
    cout << makespan << endl;

    for (const auto& job : jobs) {
        for (size_t op = 0; op < job.size(); op++) {
            if (op > 0) {
                cout << ' ';
            }

            cout << job[op].start;
        }

        cout << endl;
    }
}

// This method builds a schedule from a simple array of job ids
// becouse SA only uses a single 1D vector for faster operations
void Schedule::get_solution(const std::vector<long long>& seq, const Data& data) {
    // Tracks which operation index comes next
    std::vector<long long> op_counter(data.jobs, 0), job_ready(data.jobs, 0);

    // Finds the highest machine ID
    long long max_machine_id = 0;
    for (long long j = 0; j < data.jobs; j++)
        for (long long op = 0; op < data.machines; op++)
            max_machine_id = std::max(max_machine_id, data.machine_time[j][op].first);

    std::vector<long long> machine_ready(max_machine_id + 1, 0);

    for (long long job : seq) {
        long long op = op_counter[job]++;
        auto [machine, duration] = data.machine_time[job][op];
        // Earliest legal start time
        long long start = std::max(machine_ready[machine], job_ready[job]);
        long long end = start + duration;
        jobs[job][op] = { machine, start, end };
        machine_ready[machine] = job_ready[job] = end;
    }
    calculate_makespan();
}
