#include "inc/file.hpp"
#include <iostream>
using namespace std;

int main () {
    Data test{};

    test.get_data_taillard("./taillard/tai01.txt");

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

    test.get_data_orlib("./orlib/yn1.txt");

    for (int i = 0; i < test.jobs; i++) {
        for (int j = 0; j < test.machines; j++) {
            cout << test.machine_time[i][j].first << " " << test.machine_time[i][j].second << " ";
        }
        cout << endl;
        cout << endl;
    }

    return 0;
}
