#include "inc/file.hpp"
#include "inc/schedule.hpp"
#include <iostream>
using namespace std;

int main () {
    Data test{};

    // test.get_data_taillard("./taillard/tai01.txt", 1);
    //
    // for (int i = 0; i < test.jobs; i++) {
    //     for (int j = 0; j < test.machines; j++) {
    //         cout << test.machine_time[i][j].first << " " << test.machine_time[i][j].second << " ";
    //     }
    //     cout << endl;
    //     cout << endl;
    // }
    //
    // cout << endl;
    // cout << endl;
    // cout << endl;

    test.get_data_orlib("./orlib/yn1.txt", 1);

    for (int i = 0; i < test.jobs; i++) {
        for (int j = 0; j < test.machines; j++) {
            cout << test.machine_time[i][j].first << " " << test.machine_time[i][j].second << " ";
        }
        cout << endl;
        cout << endl;
    }

    Schedule test_schedule(test);
    cout << test_schedule.is_valid(test) << endl;

    cout << test_schedule.makespan << endl;
    cout << endl;
    
    test_schedule.print_results();


    return 0;
}
