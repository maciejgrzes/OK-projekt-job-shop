#include "inc/file.hpp"
#include "inc/schedule.hpp"
#include "inc/varya/greedy.hpp"
#include "inc/varya/sa.hpp"
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

enum class data_format {ORLIB, TAILLARD};
enum class algorithm {GREEDY, SA};

int main (int argc, char* argv[]) {

    data_format data_flag = data_format::ORLIB;
    algorithm alg = algorithm::GREEDY;
    string file_path = "";
    int num_of_jobs = 0;
    double time_limit_s = 300;

    // Parsing the values from execution arguments
    for (int i = 0; i < argc; i++) {
        if (string(argv[i]) == "-o" || string(argv[i]) == "--orlib") {
            data_flag = data_format::ORLIB;       

        } else if (string(argv[i]) == "-t" || string(argv[i]) == "--taillard") {
            data_flag = data_format::TAILLARD;

        } else if ( ( string(argv[i]) == "-f" || string(argv[i]) == "--file" ) && i + 1 <= argc) {
            file_path = argv[i+1];
            ifstream file(file_path);
            if (!file) {
                cerr << "Invalid file path!" << '\n'; 
                return 1;
            }

        } else if (string(argv[i]) == "-g" || string(argv[i]) == "--greedy") {
            alg = algorithm::GREEDY;

        } else if (string(argv[i]) == "-sa" || string(argv[i]) == "--simulated-annealing") {
            alg = algorithm::SA;

        } else if ( ( string(argv[i]) == "-n" || string(argv[i]) == "--number" ) && i + 1 <= argc) {
            num_of_jobs = stoi(argv[i+1]);

        } else if ( ( string(argv[i]) == "-ls" || string(argv[i]) == "--limit-s" ) && i + 1 <= argc) {
            time_limit_s = stod(argv[i+1]) > 300.0 ? 300.0 : stod(argv[i+1]);

        } else if ( ( string(argv[i]) == "-lm" || string(argv[i]) == "--limit-m" ) && i + 1 <= argc) {
            time_limit_s = 60 * stod(argv[i+1]) > 300.0 ? 300 : 60 * stod(argv[i+1]);

        } else if (string(argv[i]) == "-h" || string(argv[i]) == "--help") {
            cout << "arguments:" << '\n';
            cout << "-o | --orlib -> get data from orlib format" << '\n';
            cout << "-t | --taillard -> get data from taillard format" << '\n';
            cout << "-f <FILE PATH> | --file <FILE PATH> -> data file (orlib or taillard)" << '\n';
            cout << "-n <number> | --number <number> -> number of jobs to parse" << '\n';
            cout << "-ls <number> | --limit-s <number> -> time limit for the SA algorithm in seconds (default is 300 seconds)" << '\n';
            cout << "-lm <number> | --limit-m <number> -> time limit for the SA algorithm in minutes (default is 5 minutes)" << '\n';
            cout << "-g | --greedy -> use the greedy algorithm" << '\n';
            cout << "-sa | --simulated-annealing -> use the simulated annealing algorithm" << '\n';
            cout << "-h | --help -> print all available arguments (this message)" << '\n';

            cout << "If passing both limit-s and limit-m the value that was passed later will be used" << '\n';

            cout << '\n';
            cout << "default execution for `make run` is ./main --help" << '\n';
            return 0;
        }
    }

    cout << time_limit_s << '\n';

    Data data{};

    if (data_flag == data_format::ORLIB) {
        data.get_data_orlib(file_path, num_of_jobs);
    } else if (data_flag == data_format::TAILLARD) {
        data.get_data_taillard(file_path, num_of_jobs);
    } else {
        cerr << "Invalid data format flag" << '\n';
        return 1;
    }

    Schedule schedule;

    if (alg == algorithm::GREEDY) {
        schedule = greedy(data);
    } else if (alg == algorithm::SA) {
        schedule = simulated_annealing(data, time_limit_s);
    } else {
        cerr << "Invalid algorithm flag" << '\n'; 
        return 1;
    }

    if (!schedule.is_valid(data)) {
        schedule.print_results();
        cerr << "Invalid schedule" << '\n';
        return 1;
    }

    schedule.print_results();
    return 0;
}
