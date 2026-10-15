#include "inc/file.hpp"
#include <iostream>
using namespace std;

int main (int argc, char *argv[]) {
    Data test{};

    test.get_data_taillard("./taillard/tai20_20.txt");

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            cout << test.machine_time[i][j].first << " " << test.machine_time[i][j].second << endl;
        }
    }

    return 0;
}
