#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>
#include <cstring> 
#include <iomanip>
#include <chrono>

using namespace std;

void toLE(int data, int size, unsigned char* buffer) {
    for (int i = 0; i < size; ++i) {
        buffer[i] = (data >> (8 * i)) & 0xFF;
    }
}

// Convert a float to IEEE 754
void toIEEE754(float value, unsigned char* bytes) {
    union {
        float input;
        unsigned char output[4];
    } store;

    store.input = value;
    memcpy(bytes, store.output, 4);
}

void Clear(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file) fclose(file);
}

void Logger(const char* code, const char* message, const char* detail = "") {
    FILE* file = fopen("task_3/task3.log", "a"); 
    if (file != NULL) {
        fprintf(file, "Error %s: %s %s\n", code, message, detail);
        fclose(file);
    } else {
        cout << "Error opening log file" << endl;
    }
}

unsigned char Checksum(unsigned char* bytes, int length) {
    int sum = 0;
    for (int i = 0; i < length; ++i) {
        sum += bytes[i];
    }
    return ~sum + 1;
}

unsigned char Code(int aqi) {
    if (aqi > 0 && aqi < 50) return 'A';
    if (aqi >= 50 && aqi < 100) return 'B';
    if (aqi >= 100 && aqi < 150) return 'C';
    if (aqi >= 150 && aqi < 200) return 'D';
    if (aqi >= 200 && aqi < 300) return 'E';
    if (aqi >= 300 && aqi < 400) return 'F';
    if (aqi >= 400 && aqi < 500) return 'G';
    return '0';
}

char* trim(char* str) {
    char* end;

    while (*str == ' ' || *str == '\t') str++;
    if (*str == '\0') return str;

    end = str + strlen(str) - 1;
    // Remove space, tab, carriage return at the end
    while (end > str && (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')) {
        end--;
    }

    *(end + 1) = '\0';
    return str;
}

typedef struct {
    int sensor_id;
    char timestamp[20];
    float signal;
    int aqi;
    char pollution[30];
} DATAPOINT;

DATAPOINT check;

int main(int argc, char* argv[]) {
    auto start = std::chrono::high_resolution_clock::now(); // Lấy thời gian bắt đầu
    Clear("task_3/task3.log");

    // Missing input and output file
    if (argc != 3) {
        cout << "Error 03: invalid command" << endl;
        Logger("03", "invalid command");
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        cout << "Error 01: input file not found or not accessible" << endl;
        Logger("01", "input file not found or not accessible");
        return 1;
    }

    // Check for correct header format
    char id[11], time[11], value[11], aqi[11], pollution[11];
    fscanf(file, "%10[^,],%10[^,],%10[^,],%10[^,],%10[^\n]\n", id, time, value, aqi, pollution);

    strcpy(id, trim(id));
    strcpy(time, trim(time));
    strcpy(value, trim(value));
    strcpy(aqi, trim(aqi));
    strcpy(pollution, trim(pollution));

    if (strcmp(id, "id") != 0 || strcmp(time, "time") != 0 || strcmp(value, "value") != 0 ||
        strcmp(aqi, "aqi") != 0 || strcmp(pollution, "pollution") != 0) {
        cout << "Error 02: invalid CSV file format" << endl;
        Logger("02", "invalid CSV file format");
        fclose(file);
        return 1;
    }

    FILE* aqiFile = fopen(argv[2], "w");
    if (aqiFile == NULL) {
        cout << "Error 07: cannot override the hex file" << endl;
        Logger("07", "cannot override the hex file");
        fclose(file);
        return 1;
    }

    int line = 0;
    while (!feof(file)) {  // End of file is false 
        int result = fscanf(file, "%d,%19[^,],%f,%d,%29[^\n]\n", &check.sensor_id, check.timestamp, &check.signal, &check.aqi, check.pollution);
        line++;

        if (result != 5) {
            cout << "Error 04: data is missing at line " << line << endl;
            Logger("04", "data is missing", ("at line " + to_string(line)).c_str());
            fscanf(file, "%*[^\n]\n");
            continue;
        }

        // Excess line capacity
        if (line > 10000) {
            cout << "Error 06: input file is too large" << endl;
            Logger("06", "input file is too large");
            break;
        }

        unsigned char packet[16];
        packet[0] = 0xAA;
        packet[1] = 16;

        if (strlen(check.pollution) == 0)  {
            cout << "Error 04: pollution is missing at line " << line << endl;
            Logger("04", "pollution is missing", ("at line " + to_string(line)).c_str());
            continue;
        }

        if (check.signal < 0 ) {
            cout << "Error 04: invalid value at line " << line << endl;
            Logger("04", "invalid value", ("at line " + to_string(line)).c_str());
            continue;
        }

        if (check.aqi < 0 ) {
            cout << "Error 04: invalid AQI at line " << line << endl;
            Logger("04", "invalid AQI", ("at line " + to_string(line)).c_str());
            continue;
        }

        if (check.sensor_id < 0 ) {
            cout << "Error 04: invalid ID at line " << line << endl;
            Logger("04", "invalid ID", ("at line " + to_string(line)).c_str());
            continue;
        }
        packet[2] = (unsigned char)(check.sensor_id);

        // Convert timestamp
        struct tm tm = {};
        istringstream ss(check.timestamp);
        if (!(ss >> get_time(&tm, "%Y:%m:%d %H:%M:%S")) || strlen(check.timestamp) == 0) {
            cout << "Error 04: invalid time format at line " << line << endl;
            Logger("04", "invalid time format", ("at line " + to_string(line)).c_str());
            continue;
        }
        time_t timestamp = mktime(&tm);
        toLE((int)(timestamp), 4, (unsigned char*)(&packet[3]));

        // Convert signal to IEEE 754
        unsigned char pm[4];
        toIEEE754(check.signal, pm);
        for (int i = 0; i < 4; ++i) {
            packet[7 + i] = pm[i];
        }

        packet[11] = check.aqi & 0xFF;
        packet[12] = (check.aqi >> 8) & 0xFF;

        packet[13] = Code(check.aqi);
        packet[14] = Checksum(packet + 1, 13);
        packet[15] = 0xFF;

        for (int i = 0; i < 16; ++i) {
            fprintf(aqiFile, "%02x ", packet[i]);
        }
        fprintf(aqiFile, "\n");
    }

    fclose(file);
    fclose(aqiFile);


    return 0;
}
