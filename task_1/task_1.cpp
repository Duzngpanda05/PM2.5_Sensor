#include <iostream>
#include <ctime>
#include <cstdlib>
#include <sys/stat.h>
#include <cstdio>
#include <chrono>
using namespace std;

void Clear(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file) fclose(file);
}

void Logger(const char* code, const char* message, const char* details = "") {
    FILE* file = fopen("task_1/task1.log", "a"); 
    if (file != NULL) {
        fprintf(file, "Error %s: %s %s\n", code, message, details);
        fclose(file);
    } else {
        cout << "Error opening log file" << endl;
    }
}

bool readCheck(const char* file) {
    struct stat file_stat;
    if (stat(file, &file_stat) != 0) { // Write file to file_stat
        return false; // Can't access information
    }
    bool per = (file_stat.st_mode & S_IWUSR) != 0;
    return !per;
}

float random_output(void) {
    return (float)(1 + rand() % 8000) / 10;
}

int main(int argc, char* argv[]) {
    auto start = chrono::high_resolution_clock::now();
    srand(time(NULL));
    Clear("task_1/task1.log");


    if (argc != 7) {
        cout << "Error 01: invalid command" << endl;
        Logger("01", "invalid command");
        return 1;
    }

    int num_sensors = atoi(argv[2]);
    int sampling = atoi(argv[4]); // in seconds
    int interval = atoi(argv[6]); // in hours

    if (num_sensors <= 0 || sampling <= 0 || interval <= 0) {
        cout << "Error 02: invalid argument" << endl;
        Logger("02", "invalid argument");
        return 1;
    }

    const char* filename = "task_1/dust_sensor.csv";
    if (readCheck(filename)) {
        cout << "Error 03: dust_sensor.csv access denied" << endl;
        Logger("03", "dust_sensor.csv access denied");
        return 1;
    }

    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        cout << "Error 04: unable to open file" << endl;
        Logger("04", "unable to open file");
        return 1;
    }
    fprintf(file, "id,time,value\n");

    int sensor_ids[num_sensors];
    for (int i = 0; i < num_sensors; i++) {
        sensor_ids[i] = i + 1;
    }

    time_t end_time = time(NULL); // Current time as the end of measurement
    time_t start_time = end_time - interval * 3600; // Start of measurement
    int num_timestamp = interval * 3600 / sampling; // Number of timestamps
    time_t timestamps[num_timestamp];

    for (int i = 0; i < num_timestamp; i++) {
        timestamps[i] = start_time + i * sampling;
        for (int j = 0; j < num_sensors; j++) {
            char s[100];
            struct tm* time_info = localtime(&timestamps[i]);
            if (time_info == NULL) {
                cout << "Error 05: invalid timestamp" << endl;
                Logger("05", "invalid timestamp", ("at index " + to_string(i)).c_str());
                continue;
            }

            strftime(s, 100, "%Y:%m:%d %H:%M:%S", time_info);
            float signal = random_output();

            // cout << sensor_ids[j] << "," << s << "," << signal << endl;
            if (fprintf(file, "%d,%s,%.1f\n", sensor_ids[j], s, signal) < 0) {
                cout << "Error 06: write failure" << endl;
                Logger("06", "write failure", ("at sensor ID " + to_string(sensor_ids[j])).c_str());
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file);
    auto end = chrono::high_resolution_clock::now(); 
    chrono::duration<double> duration = end - start; 
 
    cout << "Execution time: " << duration.count() << " seconds" << std::endl;
    return 0;
}
