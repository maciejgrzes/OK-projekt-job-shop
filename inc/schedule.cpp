#include "schedule.hpp"
#include <algorithm>
#include <iostream>
#include <utility>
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
    // Ensure jobs and machines are not negative and that both 
    // schedule jobs and input contain the exact expected number of jobs
    if (data.jobs < 0 || data.machines < 0 ||
        jobs.size() != static_cast<size_t>(data.jobs) ||
        data.machine_time.size() != static_cast<size_t>(data.jobs)) {
        return false;
    }

    // Pre allocate the ops vector
    vector<Scheduled_operation> ops;
    if (data.jobs > 0 && data.machines > 0 && jobs[0].size() == static_cast<size_t>(data.machines)) {
        ops.reserve(data.jobs * data.machines);
    }

    for (long long j = 0; j < data.jobs; j++) {
        // Every job must contain the expected number of operations
        if (jobs[j].size() != static_cast<size_t>(data.machines) ||
            data.machine_time[j].size() != static_cast<size_t>(data.machines)) {
            return false;
        }

        for (long long op = 0; op < data.machines; op++) {
            const auto& current = jobs[j][op];

            if (current.machine != data.machine_time[j][op].first) {
                return false;
            }

            if (current.start < 0 || current.end < current.start) {
                return false;
            }

            // Check that the operation's duration matches the input data
            long long duration = data.machine_time[j][op].second;
            if (current.end - current.start != duration) {
                return false;
            }

            // Operations within a job must follow their original order.
            // An operation cannot start before the previous one finishes.
            if (op > 0 && current.start < jobs[j][op - 1].end) {
                return false;
            }

            ops.push_back(current);
        }
    }

    // Order by machine number, then by start time (and end time for zero-duration ops).
    sort(ops.begin(), ops.end(), [](const Scheduled_operation& a, const Scheduled_operation& b) {
        if (a.machine != b.machine) return a.machine < b.machine;
        if (a.start != b.start) return a.start < b.start;
        return a.end < b.end;
    });

    // Check that no two operations on the same machine overlap.
    for (size_t i = 1; i < ops.size(); i++) {
        if (ops[i].machine == ops[i - 1].machine && ops[i].start < ops[i - 1].end) {
            return false;
        }
    }

    return true;
}

void Schedule::print_results() const {
    cout << makespan << '\n';

    for (const auto& job : jobs) {
        for (size_t op = 0; op < job.size(); op++) {
            if (op > 0) {
                cout << ' ';
            }
            cout << job[op].start;
        }
        cout << '\n';
    }
}

// This method builds a schedule from a simple array of job ids
// because SA only uses a single 1D vector for faster operations
void Schedule::get_solution(const vector<long long>& seq, const Data& data) {
    // Tracks which operation index comes next
    vector<long long> op_counter(data.jobs, 0), job_ready(data.jobs, 0);

    // Finds the highest machine ID
    long long max_machine_id = 0;
    for (long long j = 0; j < data.jobs; j++)
        for (long long op = 0; op < data.machines; op++)
            max_machine_id = max(max_machine_id, data.machine_time[j][op].first);

    vector<long long> machine_ready(max_machine_id + 1, 0);

    for (long long job : seq) {
        long long op = op_counter[job]++;
        auto [machine, duration] = data.machine_time[job][op];
        // Earliest legal start time
        long long start = max(machine_ready[machine], job_ready[job]);
        long long end = start + duration;
        jobs[job][op] = { machine, start, end };
        machine_ready[machine] = job_ready[job] = end;
    }
    calculate_makespan();
}
