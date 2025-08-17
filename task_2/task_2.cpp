#include <iostream>
#include <string>
#include <cstdio>
#include <string.h>
#include <chrono>

using namespace std;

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

void Clear(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file) fclose(file);
}

void Logger(const char* code, const char* message, const char* details = "") {
    FILE* file = fopen("task_2/task2.log", "a"); 
    if (file != NULL) {
        fprintf(file, "Error %s: %s %s\n", code, message, details);
        fclose(file);
    } else {
        cout << "Error opening log file" << endl;
    }
}

int get_num_datapoint(FILE* file) {
    
    int num_datapoint = -1;
    char line[100];

    // fgets đọc từ file, lưu vào line và giới hạn bởi buffer sizeof(line)
    // đến khi ko đọc được gì (hết data) nó sẽ return nullptr
    while (fgets(line, sizeof(line), file) != nullptr) {
        num_datapoint++;
    }
    rewind(file); //đẩy file pointer về lại vị trí ban đầu
    return num_datapoint;
}

int AqiToPollution(int aqi) {     
     if (aqi > 0 && aqi < 50) {
        return 1;
    } else if (aqi >= 50 && aqi < 100) {
        return 2;
    } else if (aqi >= 100 && aqi < 150) {
        return 3;
    } else if (aqi >= 150 && aqi < 200) {
        return 4;
    } else if (aqi >= 200 && aqi < 300) {
        return 5;
    } else if (aqi >= 300 && aqi < 400) {
        return 6;
    } else if (aqi >= 400 && aqi < 500) {
        return 7;
    } 
    return -1;
}

string getPollution(int index){
    if (index == 1) { return "Good"; }
    if (index == 2) { return "Moderate"; }
    if (index == 3) { return "Slightly unhealthy"; }
    if (index == 4) { return "Unhealthy"; }
    if (index == 5) { return "Very unhealthy"; }
    if (index == 6) { return "Hazardous"; }
    if (index == 7) { return "Extremely hazardous"; }
      return "Unknown";
}

// Định nghĩa datapoint 
typedef struct {
    int sensor_id;
    char timestamp[20];
    float signal;
    int hour;
    int day;
    int month;
    float aqi;
    string pollution;
    // int year;
} DATAPOINT;

// Trích xuất thông tin về giờ
int getHour(const string& timeStamp) {return stoi(timeStamp.substr(11, 2));}

// Trích xuất thông tin ngày
int getDay(const string& timeStamp){return stoi(timeStamp.substr(8, 2));} 

// Trích xuất thông tin tháng
int getMonth(const string& timeStamp) {return stoi(timeStamp.substr(5, 2));}

// Trích xuất thông tin về năm
int getYear(const string& timeStamp) {return stoi(timeStamp.substr(0, 4));}

// Hàm chuyển đổi về AQI
void toAqi(float avg_concentration, float& aqi, string& pollution) {
    if (avg_concentration >= 0 && avg_concentration < 12) {
        aqi = (50.0 / 12) * avg_concentration;
        pollution = "Good";
    } else if (avg_concentration >= 12 && avg_concentration < 35.5) {
        aqi = ((100.0 - 50) / (35.5 - 12)) * (avg_concentration - 12) + 50;
        pollution = "Moderate";
    } else if (avg_concentration >= 35.5 && avg_concentration < 55.5) {
        aqi = ((150.0 - 100) / (55.5 - 35.5)) * (avg_concentration - 35.5) + 100;
        pollution = "Slightly unhealthy";
    } else if (avg_concentration >= 55.5 && avg_concentration < 150.5) {
        aqi = ((200.0 - 150) / (150.5 - 55.5)) * (avg_concentration - 55.5) + 150;
        pollution = "Unhealthy";
    } else if (avg_concentration >= 150.5 && avg_concentration < 250.5) {
        aqi = ((300.0 - 200) / (250.5 - 150.5)) * (avg_concentration - 150.5) + 200;
        pollution = "Very unhealthy";
    } else if (avg_concentration >= 250.5 && avg_concentration < 350.5) {
        aqi = ((400.0 - 300) / (350.5 - 250.5)) * (avg_concentration - 250.5) + 300;
        pollution = "Hazardous";
    } else if (avg_concentration >= 350.5 && avg_concentration <= 550.5) {
        aqi = ((500.0 - 400) / (550.5 - 350.5)) * (avg_concentration - 350.5) + 400;
        pollution = "Extremely hazardous";
    } else {
        aqi = 0;
        pollution = "Out of range";
    }
}
// Check xem có phải ngày cuối tháng không
int check_last_date(int day, int month) {
    if (day == 31) {
        return (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12);
    }
    if (day == 30) {
        return (month == 4 || month == 6 || month == 9 || month == 11);
    }
    if (day == 28) {
        return (month == 2);
    }
    return 0;
}

int get_num_sensor(FILE* file) {
    int num_sensor = 0;
    char line[100];
    DATAPOINT check;
    fscanf(file, "%*s");
    while (fscanf(file, "%d,%19[^,],%f\n", &check.sensor_id, check.timestamp, &check.signal) == 3) {
        if (check.sensor_id==num_sensor+1) num_sensor=check.sensor_id;
        else break;
    }
    rewind(file); //đẩy file pointer về lại vị trí ban đầu
    return num_sensor;
}


void switching(float* pa, float* pb){
    float temp;
    temp = *pa;
    *pa = *pb;
    *pb = temp;
}

//number là số phần tử trong array
void bubble_sorting(int number, float* array){
    for (int i = number-1; i>=0; i--){
        for (int j=0; j<i; j++){
            if (array[j]>array[j+1]) switching(&array[j],&array[j+1]);
        }
    }
}

float find_median(int number, float* array){
    float median;
    if (number%2==1) median=array[number/2];
    else median=(array[number/2]+array[number/2-1])/2;
    return median; 
}

int main(int argc, char* argv[]){
    auto start = chrono::high_resolution_clock::now();
    Clear("task_2/task2.log");

    // ******************************************TASK_2.1******************************************

    if(argc != 2){
        cout << "Error 03: invalid command" << endl;
         Logger("03", "invalid command");
    }

    char* dir = argv[1];
    FILE *file;
    file = fopen(dir,"r");
    if (file==NULL){
        cout << "Error 01: input file not found or not accessible" << endl;
        Logger("01", "input file not found or not accessible");
        return 1;
    }

    char id[11], time[11], value[11];
    fscanf(file, "%10[^,],%10[^,],%10[^\n]\n", id, time, value);
   
    strcpy(id, trim(id));
    strcpy(time, trim(time));
    strcpy(value, trim(value));

    if (strcmp(id, "id") != 0 || strcmp(time, "time") != 0 || strcmp(value, "value") != 0){
        cout << "Error 02: invalid csv file format" << endl;
        Logger("02", "invalid csv file format");
    }

    int num_datapoint = get_num_datapoint(file);
    DATAPOINT outlier[num_datapoint];
    DATAPOINT valid[num_datapoint];
    DATAPOINT check;
    
    int read=0;
    int index1=0;
    int index2=0;
    
    // Tim simulation time
    rewind(file);
    int hour = -1;
    char timestamp2[20];
    int prev_hour = 0;
    int line = 0; 
    while (int status = (fscanf(file, "%d,%19[^,],%f\n", &check.sensor_id, check.timestamp, &check.signal) == 3) ) {
        line ++;

        if (status == 0){
            cout << "Error 04: data is missing at line " << line << endl;
            Logger("04", "data is missing", ("at line " + to_string(line)).c_str());
            fscanf(file, "%*[^\n]\n");
            continue;
        }

        if( check.sensor_id <0 ){
            cout << "Error 04: invalid ID at line " << line << endl;
            Logger("04", "invalid ID", ("at line " + to_string(line)).c_str());

            continue;
        }
        
        if( strlen(check.timestamp) == 0 ){
            cout << "Error 04: invalid time at line " << line << endl;
            Logger("04", "invalid time", ("at line " + to_string(line)).c_str());
            continue;
        }

        if( check.signal < 0 ){
            cout << "Error 04: invalid value at line " << line << endl;
            Logger("04", "invalid value", ("at line " + to_string(line)).c_str());
            continue;
        }

        if (line > 10000){ 
            cout << "Error 06: input file is too large" << endl;
            Logger("06", "input file is too large");
            break;
        }

        strcpy(timestamp2, check.timestamp);
        check.hour = getHour(timestamp2);
        if (check.hour-prev_hour) hour++;
        prev_hour = check.hour;
    }
    rewind(file);

    //phân loại outlier và valid vào 2 structs riêng biệt
    fscanf(file, "%*s");
    while (fscanf(file, "%d,%19[^,],%f\n", &check.sensor_id, check.timestamp, &check.signal) == 3) {
        // cout << "check: " << check.sensor_id << ", " << check.timestamp << ", " << check.signal << endl;
        if (check.signal < 3 || check.signal > 550.5) {
            outlier[index1] = check;
            index1++;
        } else {
            valid[index2] = check;
            index2++;
        }
    }
    fclose(file);


    //Viết vào file outlier
    FILE *outlierfile;
    outlierfile=fopen("task_2/dust_outlier.csv","w");
    if (outlierfile==NULL){
        cout << "Error 01: input file dust_outlier.csv not found or not accessible" << endl;
        Logger("01", "input file dust_outlier.csv not found or not accessible");
        return 1;
    }
    fprintf(outlierfile, "number of outliers: %d\n", index1);
    fprintf(outlierfile, "id,time,value\n");
    for (int j=0; j<index1; j++){
            // cout << outlier[j].sensor_id << "," << outlier[j].timestamp << "," << outlier[j].signal << endl;
            fprintf(outlierfile,"%d,%s,%.1f\n",outlier[j].sensor_id,outlier[j].timestamp,outlier[j].signal);
        }  
    fclose(outlierfile);


    // Viết vào file valid
    FILE *validfile;
    validfile=fopen("task_2/dust_valid.csv","w");
    if (validfile==NULL){
        cout << "Error 01: input file dust_valid.csv not found or not accessible"<< endl;
        Logger("01", "input file dust_valid.csv not found or not accessible");
        return 1;
    }
    fprintf(validfile, "id,time,value\n");
    for (int j=0; j<index2; j++){
            fprintf(validfile,"%d,%s,%.1f\n",valid[j].sensor_id,valid[j].timestamp,valid[j].signal);
        }  
    fclose(validfile);
    cout <<"Task2.1 ran OK\n";

    // ******************************************TASK_2.2******************************************
    
    FILE *validfile2;
    validfile2=fopen("task_2/dust_valid.csv","r");
    if (validfile2==NULL){
        cout << "Error 01: input file dust_valid.csv not found or not accessible" <<endl;
        Logger("01", "input file dust_valid.csv not found or not accessible");
        return 1;
    }

    //số sensor - tháng - ngày - giờ
    static float signal_sum[50][13][32][24] = {0}; 
    static float signal_count[50][13][32][24] = {0};


    //Duyệt hết dữ liệu
    fscanf(validfile2, "%*s");
    while (fscanf(validfile2, "%d,%19[^,],%f\n", &check.sensor_id, check.timestamp, &check.signal) == 3) {
        string timestamp = check.timestamp;
        check.hour = getHour(timestamp);
        check.day = getDay(timestamp);
        check.month = getMonth(timestamp);

        if (check.hour!=23){
            signal_sum[check.sensor_id][check.month][check.day][check.hour+1]+=check.signal;
            signal_count[check.sensor_id][check.month][check.day][check.hour+1]++;
        }
        else{
            if(check_last_date(check.day,check.month)){
                // Lưu vào ngày đầu tháng sau
                signal_sum[check.sensor_id][check.month+1][1][0]+=check.signal;
                signal_count[check.sensor_id][check.month+1][1][0]++;
            }
            else{
                signal_sum[check.sensor_id][check.month][check.day+1][0]+=check.signal;
                signal_count[check.sensor_id][check.month][check.day+1][0]++;
            }
        }
    }
    fclose(validfile2);

    FILE* aqiFile = fopen("task_2/dust_aqi.csv", "w");
    if (aqiFile == NULL) {
        cout << "Error 01: input file dust_aqi_hourly.csv not found or not accessible" << endl;
        Logger("01", "input file dust_aqi_hourly.csv not found or not accessible");
        return 1;
    }
    fprintf(aqiFile, "id,time,value,aqi,pollution\n");
    for (int month = 1; month <= 12; ++month){
        for (int day = 1; day <= 31; ++day){
            for (int hour = 0; hour < 24; ++hour){
                for (int sensor_id = 1; sensor_id < 20; ++sensor_id) {
                    if (signal_count[sensor_id][month][day][hour] > 0){
                        float avg_concentration = signal_sum[sensor_id][month][day][hour] / signal_count[sensor_id][month][day][hour];
                        float aqi;
                        string pollution;
                        toAqi(avg_concentration, aqi, pollution);
                        fprintf(aqiFile, "%d,2024:%02d:%02d %02d:00:00,%.1f,%.0f,%s\n",
                        sensor_id, month, day, hour , avg_concentration, aqi, pollution.c_str());
                    }
                }
            }
        }
    }
    fclose(aqiFile);


    cout <<"Task2.2 ran OK\n";
    // ******************************************TASK_2.3******************************************



    FILE *validfile3;
    validfile3=fopen("task_2/dust_valid.csv","r");
    if (validfile3==NULL){
        cout << "Error 01: input file dust_valid.csv not found or not accessible" << endl;
        Logger("01", "input file dust_valid.csv not found or not accessible");
        return 1;
    }

    int num_sensor = get_num_sensor(file);
    int data_per_sensor = num_datapoint/num_sensor;
    
    DATAPOINT display[num_sensor+1][4] ;
    DATAPOINT sensor_sorted[num_sensor+1][data_per_sensor] ;
     //0 for max, 1 for min, 2 for mean, 3 for median;


    fscanf(validfile3, "%*s");
    int index[num_sensor + 1];
    while (fscanf(validfile3, "%d,%19[^,],%f\n", &check.sensor_id, check.timestamp, &check.signal) == 3) {
        sensor_sorted[check.sensor_id][index[check.sensor_id]] = check;
        if((check.sensor_id<=num_sensor)&&((check.signal>=3.0)&&(check.signal<=550.5))) index[check.sensor_id]++; //cho an toàn
    }

    //Find max and min and mean
    for (int i=1; i<=num_sensor; i++){
        DATAPOINT max = sensor_sorted[i][0];
        DATAPOINT min = sensor_sorted[i][0];
        float sum = 0;
        for (int j=0; j<=index[i]-1; j++){
            if (sensor_sorted[i][j].signal>max.signal) max=sensor_sorted[i][j]; //max
            if ((sensor_sorted[i][j].signal<min.signal)&&(sensor_sorted[i][j].signal>=3)) min=sensor_sorted[i][j]; //min
            sum+=sensor_sorted[i][j].signal; //for the mean
        }
        display[i][0] = max;
        display[i][1] = min;
        display[i][2].signal = sum/index[i];
    }

    //Find median
    for (int i=1; i<=num_sensor; i++){
        float list_temp[index[i]];
        for (int j=0; j<=index[i]-1; j++){
            list_temp[j]=sensor_sorted[i][j].signal;
        } 
        bubble_sorting(index[i],list_temp);
        float temp_median=find_median(index[i],list_temp);
        display[i][3].signal = temp_median;
    }

    fclose(validfile3);

    FILE* summaryFile = fopen("task_2/summary.csv", "w");
    if (summaryFile == NULL) {
        cout << "Error 01: input file summary.csv not found or not accessible" << endl;
        Logger("01", "input file summary.csv not found or not accessible");

        return 1;
    }
    fprintf(summaryFile, "id,parameter,time,value\n");

    for(int i=1; i<=num_sensor;i++){
        fprintf(summaryFile,"%d,max,%s,%.1f\n",i,display[i][0].timestamp,display[i][0].signal); //max
        fprintf(summaryFile,"%d,min,%s,%.1f\n",i,display[i][1].timestamp,display[i][1].signal); //min
        fprintf(summaryFile,"%d,mean,%d:00:00,%.2f\n",i,hour,display[i][2].signal); //mean
        fprintf(summaryFile,"%d,median,%d:00:00,%.1f\n",i,hour,display[i][3].signal); //median
    }
    fclose(summaryFile);

    cout <<"Task2.3 ran OK\n";
    // ******************************************TASK_2.4******************************************


    FILE *aqifile1;
    aqifile1=fopen("task_2/dust_aqi.csv","r");
    if (aqifile1==NULL){
        cout << "Error 01: input file dust_aqi.csv not found or not accessible";
        Logger("01", "input file dust_aqi.csv not found or not accessible");
        return 1;
    }
    static int a[50][8] = {0};

    fscanf(aqifile1, "%*s");
    char pollution[30];
    while (fscanf(aqifile1, "%d,%19[^,],%f,%f,%29[^\n]\n", &check.sensor_id, check.timestamp, &check.signal, &check.aqi, pollution) == 5) {
        check.pollution = string(pollution); 
            int condition_Index = AqiToPollution(check.aqi);
            int id = check.sensor_id;
            a[id][condition_Index]++;
        
    }

   fclose(aqifile1);

    FILE* statFile = fopen("task_2/dust_statistics.csv", "w");
        if (statFile == NULL) {
            cout << "Error 01: input file dust_statistics.csv not found or not accessible" << endl;
            Logger("01", "input file dust_statistics.csv not found or not accessible");
            return 1;
        }
    
    fprintf(statFile, "id,pollution,duration\n");
    for(int id = 1; id <= check.sensor_id; id++){
        for(int Cond = 1; Cond <= 7; Cond++){
            if (a[id][Cond] >= 0) {
                string pollution = getPollution(Cond);
                fprintf(statFile, "%d, %s, %d\n", id, pollution.c_str(), a[id][Cond]);
            }
        }
    }
    fclose(statFile);
    cout <<"Task2.4 ran OK\n";

    auto end = chrono::high_resolution_clock::now(); 
    chrono::duration<double> duration = end - start; 
 
    cout << "Execution time: " << duration.count() << " seconds" << std::endl;
    return 0;
}