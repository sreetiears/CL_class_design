#include <stdio.h>
#include <string.h>

#include "flight.h"

// 清空输入缓冲区：把当前输入行剩下的字符全部读掉
static void clear_input(void) {
  int ch;

  do {
    ch = getchar();
  } while (ch != '\n' && ch != EOF);
}

// 1. 按航班号查询
static void flight_num(void) {
  char flight_nob[16];
  int index;

  printf("请输入要查询的航班号: ");
  if (scanf("%15s", flight_nob) != 1) {
    clear_input();
    printf("输入无效。\n");
    return;
  }

  index = find_flight(flight_nob);
  if (index == -1) {
    printf("未找到航班号为 %s 的航班。\n", flight_nob);
    return;
  }

  print_header();
  print_flight(index);
  printf("共找到 1 条航班。\n");
}

// 2. 按起始站查询
static void query_origin(void) {
  char origin[32];
  int i;
  int count = 0;

  printf("请输入起始站: ");
  if (scanf("%31s", origin) != 1) {
    clear_input();
    printf("输入无效。\n");
    return;
  }

  for (i = 0; i < flight_cont; i++) {
    if (strcmp(flights[i].origin, origin) == 0) {
      if (count == 0) {
        print_header();
      }
      print_flight(i);
      count++;
    }
  }

  if (count == 0) {
    printf("未找到起始站为 %s 的航班。\n", origin);
  } else {
    printf("共找到 %d 条航班。\n", count);
  }
}

// 3. 按终点站查询
static void query_destination(void) {
  char destination[32];
  int i;
  int count = 0;

  printf("请输入终点站: ");
  if (scanf("%31s", destination) != 1) {
    clear_input();
    printf("输入无效。\n");
    return;
  }

  for (i = 0; i < flight_cont; i++) {
    if (strcmp(flights[i].destination, destination) == 0) {
      if (count == 0) {
        print_header();
      }
      print_flight(i);
      count++;
    }
  }

  if (count == 0) {
    printf("未找到终点站为 %s 的航班。\n", destination);
  } else {
    printf("共找到 %d 条航班。\n", count);
  }
}

// 4. 按飞行时间查询（分钟）
static void duration(void) {
  int time;
  int i;
  int count = 0;

  printf("请输入飞行时间（分钟）: ");
  if (scanf("%d", &time) != 1) {
    clear_input();
    printf("输入无效。\n");
    return;
  }

  for (i = 0; i < flight_cont; i++) {
    if (flights[i].duration == time) {
      if (count == 0) {
        print_header();
      }
      print_flight(i);
      count++;
    }
  }

  if (count == 0) {
    printf("未找到飞行时间为 %d 分钟的航班。\n", time);
  } else {
    printf("共找到 %d 条航班。\n", count);
  }
}

// 5. 航线详情查询与满舱/暂停状态判断
static void query_detail(void) {
  char flight_nob[16];
  char origin[32];
  char destination[32];
  int index = -1;
  int i;

  printf("请输入航班号: ");
  if (scanf("%15s", flight_nob) != 1) {
    clear_input();
    printf("输入无效。\n");
    return;
  }
  printf("请输入起始站: ");
  if (scanf("%31s", origin) != 1) {
    clear_input();
    printf("输入无效。\n");
    return;
  }
  printf("请输入终点站: ");
  if (scanf("%31s", destination) != 1) {
    clear_input();
    printf("输入无效。\n");
    return;
  }

  // 航班号、起始站、终点站三者必须同时匹配
  for (i = 0; i < flight_cont; i++) {
    if (strcmp(flights[i].flight_nob, flight_nob) == 0 &&
        strcmp(flights[i].origin, origin) == 0 &&
        strcmp(flights[i].destination, destination) == 0) {
      index = i;
      break;
    }
  }

  if (index == -1) {
    printf("未找到匹配的航线（航班号 %s,起始站 %s,终点站 %s)。\n",
           flight_nob, origin, destination);
    return;
  }

  print_header();
  print_flight(index);

  // 状态优先级：暂停 > 满舱 > 正常
  if (strcmp(flights[index].status, "正常") != 0) {
    printf("状态判断：该航线已暂停，原因：%s\n", flights[index].status);
  } else if (flights[index].rem_ticket <= 0) {
    printf("状态判断：该航线已满舱（无余票），无法订票。\n");
  } else {
    printf("状态判断：该航线未满舱，当前余票/定额 = %d/%d。\n",
           flights[index].rem_ticket, flights[index].capacity);
  }
}

void query_flight(void) {
  int choice;
  int ret;

  while (1) {
    printf("\n=== 查询航线信息 ===\n");
    printf("1. 按航班号查询\n");
    printf("2. 按起始站查询\n");
    printf("3. 按终点站查询\n");
    printf("4. 按飞行时间查询\n");
    printf("5. 查询航线详情（满舱/暂停判断）\n");
    printf("0. 返回主菜单\n");
    printf("请输入查询选项: ");

    ret = scanf("%d", &choice);
    if (ret != 1) {
      clear_input();
      if (ret == EOF) {
        return;
      }
      printf("输入无效，请输入 0~5 的数字。\n");
      continue;
    }

    switch (choice) {
    case 1:
      flight_num();
      break;
    case 2:
      query_origin();
      break;
    case 3:
      query_destination();
      break;
    case 4:
      duration();
      break;
    case 5:
      query_detail();
      break;
    case 0:
      return;
    default:
      printf("无效选项，请输入 0~5 的数字。\n");
      break;
    }
  }
}
