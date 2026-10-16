#include "schedule.hpp"
#include "file.hpp"
#include <algorithm>

void Schedule::calculate_makespan() {
    for (auto job : jobs) {
        for (auto op : job) {
            makespan = std::max(makespan, op.end);
        }
    }
}

// Add the machine nubmer, start and end times
// to the Schedule structure upon initializing it
Schedule::Schedule(const Data& data) : jobs(data.jobs) {
    for (int j = 0; j < data.jobs; j++) {
        int current_time = 0;
        for (int op = 0; op < data.machines; op++) {
            int machine = data.machine_time[j][op].first;
            int duration = data.machine_time[j][op].second;

            jobs[j].push_back({
                machine,
                current_time,
                current_time + duration
            });

            current_time += duration;
        }
    }

    calculate_makespan();
}
