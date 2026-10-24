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

void Schedule::get_solution(const Solution& solution, const Data& data) {
    for (int j = 0; j < data.jobs; j++) {
        for (int op = 0; op < data.machines; op++) {
            int start = solution.start_times[j][op];
            int duration = data.machine_time[j][op].second;

            jobs[j][op].start = start;
            jobs[j][op].end = start + duration;
        }
    }

    calculate_makespan();
}
