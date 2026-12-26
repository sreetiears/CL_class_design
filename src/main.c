#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "flight.h"

Flight flights[MAX_FLIGHTS];
int flight_cont = 0;

// 自动导入5条航班信息，这五条里包含了正常、满仓、异常三种状态
void init_flight(void) {
  Flight example[5] = {{"CA1001", "北京", "上海", "B-2445", "08:00", "10:15",
                        135, 180, 45, "正常"},
                       {"MU2002", "上海", "广州", "B-6572", "11:30", "14:00",
                        150, 160, 20, "正常"},
                       {"CZ3003", "广州", "成都", "B-9910", "13:20", "15:50",
                        150, 150, 12, "正常"},
                       {"HU4004", "北京", "深圳", "B-5188", "15:00", "18:20",
                        200, 180, 0, "正常"},
                       {"ZH5005", "杭州", "北京", "B-3021", "19:10", "21:20",
                        130, 140, 38, "强对流天气暂停"}};

  for (int i = 0; i < 5; i++) {
    flights[i] = example[i];
  }

  flight_cont = 5;
}

// 打印表头与分界线
void print_header(void) {
  printf("\n航班号   起始站 终点站 飞机号   起飞    降落    飞行(分) 定额   "
         "余票   状态\n");
  printf("---------------------------------------------------------------------"
         "---------------\n");
}

// 按航班查找
int find_flight(const char *flight_nob) {
  for (int i = 0; i < flight_cont; i++) {

    if (strcmp(flights[i].flight_nob, flight_nob) == 0) {
      return i;
    }

  }
  return -1;
}

// 打印某航班
void print_flight(int index) {
  printf("%-8s %-8s %-8s %-8s %-7s %-7s %-8d %-6d %-6d %s\n",
         flights[index].flight_nob, flights[index].origin,
         flights[index].destination, flights[index].plane_nob,
         flights[index].takeoff_time, flights[index].land_time,
         flights[index].duration, flights[index].capacity,
         flights[index].rem_ticket, flights[index].status);
}

int main(void) {
#ifdef _WIN32
  SetConsoleOutputCP(65001);
  SetConsoleCP(65001);
#endif


  init_flight();

  int choice;
  while (1) {
    printf("\n=== 民航机场航班订票系统 ===\n");
    printf("1. 航班信息录入\n");
    printf("2. 航班信息浏览\n");
    printf("3. 查询航线信息\n");
    printf("4. 修改/暂停航线\n");
    printf("5. 删除某条航线\n");
    printf("0. 退出系统\n");
    printf("请输入选项: ");

    if (scanf("%d", &choice) != 1) {
      break;
    }

    switch (choice) {
    case 1:
      add_flight();
      break;
    case 2:
      browse_flight();
      break;
    case 3:
      query_flight();
      break;
    case 4:
      change_flight();
      break;
    case 5:
      del_flight();
      break;
    case 0:
      return 0;

    default:
      printf("无效选项\n");
    }
  }
  return 0;
}