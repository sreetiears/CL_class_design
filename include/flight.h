#ifndef FLIGHT_H
#define FLIGHT_H

#define MAX_FLIGHTS 50

typedef struct{
    char flight_nob[16];
    char origin[32];
    char destination[32];
    char plane_nob[16];
    char takeoff_time[16];
    char land_time[16];
    int duration; // 飞行时间（minute）
    int capacity;
    int rem_ticket;
    char status[32]; // 状态。直接存“正常”或“（原因）”
} Flight;

extern Flight flights[MAX_FLIGHTS];
extern int flight_cont;

// global base tools

void init_flight(void); // 自动导入航班信息
void print_header(void); // 打印表头与分界线
int find_flight(const char *flight_nob); // 按航班号在数组找,输入航班信息，返回数组下标
void print_flight(int index); // 打印flight[index]

// 录入与浏览

void add_flight(void);
void browse_flight(void);

// 查询
void query_flight(void);

// 修改与删除
void change_flight(void);
void del_flight(void);


#endif