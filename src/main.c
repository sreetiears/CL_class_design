#include <stdio.h>
#include <string.h>

Flight flights[MAX_FLIGHTS];
int flight_cont = 0;

// 自动导入5条航班信息，这五条里包含了正常、满仓、异常三种状态
void init_flight(void){
    Flight example[5] = {
        {"CA1001", "北京", "上海", "B-2445", "08:00", "10:15", 135, 180, 45, "正常"},
        {"MU2002", "上海", "广州", "B-6572", "11:30", "14:00", 150, 160, 20, "正常"},
        {"CZ3003", "广州", "成都", "B-9910", "13:20", "15:50", 150, 150, 12, "正常"},
        {"HU4004", "北京", "深圳", "B-5188", "15:00", "18:20", 200, 180, 0,  "正常"},
        {"ZH5005", "杭州", "北京", "B-3021", "19:10", "21:20", 130, 140, 38, "强对流天气暂停"}
    };

    for (int i = 0; i < 5; i++){
        flights[i] = example[i];
    }

    flight_cont = 5;
}

// 打印表头与分界线
void print_header(void){
    printf("\n航班号   起始站 终点站 飞机号   起飞    降落    飞行(分) 定额   余票   状态\n");
    printf("------------------------------------------------------------------------------------\n");
}

// 按航班查找
int find_flight(const char *flight_nob){
    for (int i = 0; i < flight_cont; i++){

        if (strcmp(flights[i].flight_nob,flight_nob) == 0){
            return i;
        }

        return -1;

    }
}

// 打印某航班
void print_flight(int index){
    Flight *f_point = &flight[index];
    printf("%-8s %-8s %-8s %-8s %-8s %-8s %-8d %-8d %-8d %s\n",
           Flights[index].flight_nob,
           Flights[index].origin,
           Flights[index].destination,
           Flights[index].plane_nob,
           Flights[index].takeoff_time,
           Flights[index].land_time,
           Flights[index].duration,
           Flights[index].capacity,
           Flights[index].rem_ticket,
           Flights[index].status);

}