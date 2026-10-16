#include "inc/file.hpp"
#include "inc/schedule.hpp"
#include <iostream>
using namespace std;

int main () {
    Data test{};

    test.get_data_taillard("./taillard/tai01.txt", 1);

    for (int i = 0; i < test.jobs; i++) {
        for (int j = 0; j < test.machines; j++) {
            cout << test.machine_time[i][j].first << " " << test.machine_time[i][j].second << " ";
        }
        cout << endl;
        cout << endl;
    }

    cout << endl;
    cout << endl;
    cout << endl;

    // test.get_data_orlib("./orlib/yn1.txt");
    //
    // for (int i = 0; i < test.jobs; i++) {
    //     for (int j = 0; j < test.machines; j++) {
    //         cout << test.machine_time[i][j].first << " " << test.machine_time[i][j].second << " ";
    //     }
    //     cout << endl;
    //     cout << endl;
    // }

    Schedule test_schedule(test);

    cout << test_schedule.makespan << endl;
    cout << endl;
    

    for (int i = 0; i < test_schedule.jobs.size(); i++) {
        for (int j = 0; j < test_schedule.jobs[i].size(); j++) {
            cout << test_schedule.jobs[i][j].machine << endl;
            cout << test_schedule.jobs[i][j].start << endl;
            cout << test_schedule.jobs[i][j].end << endl;
        }
    }


    return 0;
}
