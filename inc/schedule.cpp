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
    if (jobs.size() != static_cast<size_t>(data.jobs)) {
        return false;
    }

    long long min_machine = 0;
    long long max_machine = 0;
    bool first_op = true;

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
            long long duration = data.machine_time[j][op].second;
            if (current.end - current.start != duration) {
                return false;
            }

            // Operations within a job must follow their original order.
            // An operation cannot start before the previous one finishes.
            if (op > 0 && current.start < jobs[j][op - 1].end) {
                return false;
            }

            if (first_op) {
                min_machine = max_machine = current.machine;
                first_op = false;
            } else {
                min_machine = min(min_machine, current.machine);
                max_machine = max(max_machine, current.machine);
            }
        }
    }

    if (first_op) {
        return true;
    }

    // Group intervals by machine, sort by start time, and check for overlaps.
    if (min_machine >= 0 && max_machine <= max<long long>(data.machines * 4, 1000000)) {
        vector<size_t> counts(max_machine + 1, 0);
        for (int j = 0; j < data.jobs; j++) {
            for (int op = 0; op < data.machines; op++) {
                counts[jobs[j][op].machine]++;
            }
        }

        vector<vector<pair<long long, long long>>> by_machine(max_machine + 1);
        for (long long m = 0; m <= max_machine; m++) {
            by_machine[m].reserve(counts[m]);
        }

        for (int j = 0; j < data.jobs; j++) {
            for (int op = 0; op < data.machines; op++) {
                const auto& cur = jobs[j][op];
                by_machine[cur.machine].push_back({cur.start, cur.end});
            }
        }

        for (auto& intervals : by_machine) {
            if (intervals.size() <= 1) continue;
            sort(intervals.begin(), intervals.end());

            long long max_end = intervals[0].second;
            for (size_t i = 1; i < intervals.size(); i++) {
                if (intervals[i].first < max_end) {
                    return false;
                }
                max_end = max(max_end, intervals[i].second);
            }
        }
        return true;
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
