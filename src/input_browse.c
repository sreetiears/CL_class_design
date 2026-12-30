#include <stdio.h>
#include <string.h>

#include "flight.h"
static int read_line(char *buf, int size) {
  int len;
  if (fgets(buf, size, stdin) == NULL) {
    buf[0] = '\0';
    return 0;
  }

  len = (int)strlen(buf);
  while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
    buf[--len] = '\0';
  }
  return 1;
}
static void clear_input_buffer(void) {
  int c;

  while ((c = getchar()) != '\n' && c != EOF) {
  }
}
static int parse_time(const char *str, int *minutes) {
  int h = 0, m = 0;

  if (strlen(str) != 5 || str[2] != ':') {
    return 0;
  }
  if (sscanf(str, "%d:%d", &h, &m) != 2) {
    return 0;
  }
  if (h < 0 || h > 23 || m < 0 || m > 59) {
    return 0;
  }

  *minutes = h * 60 + m;
  return 1;
}
static int calc_duration(const char *takeoff, const char *land) {
  int t = 0, l = 0;

  if (!parse_time(takeoff, &t) || !parse_time(land, &l)) {
    return -1;
  }
  if (l <= t) {
    l += 24 * 60; /* 跨零点，按第二天降落计算 */
  }
  return l - t;
}
void add_flight(void) {
  Flight f;
  char buf[64];
  char status[32];
  int capacity = 0, rem_ticket = 0, duration = 0, time_t = 0, time_l = 0;

  printf("\n================ 航班信息录入 ================\n");

  /* 0. 数组上限检查，防止写入越界 */
  if (flight_cont >= MAX_FLIGHTS) {
    printf("航班表已满（最多 %d 条），无法继续录入。\n", MAX_FLIGHTS);
    return;
  }
  clear_input_buffer();
  while (1) {
    printf("航班号：");
    if (!read_line(buf, sizeof(buf))) {
      return;
    }
    if (strcmp(buf, "0") == 0) {
      printf("已取消本次录入。\n");
      return;
    }
    if (buf[0] == '\0') {
      printf(">> 航班号不能为空，请重新输入。\n");
      continue;
    }
    if ((int)strlen(buf) >= (int)sizeof(f.flight_nob)) {
      printf(">> 航班号过长，请重新输入。\n");
      continue;
    }
    if (find_flight(buf) >= 0) {
      printf(">> 航班号 %s 已存在，不允许重复录入，请重新输入。\n", buf);
      continue;
    }
    strcpy(f.flight_nob, buf);
    break;
  }
  while (1) {
    printf("起始站：");
    if (!read_line(f.origin, sizeof(f.origin))) {
      return;
    }
    if (f.origin[0] == '\0') {
      printf(">> 起始站不能为空，请重新输入。\n");
      continue;
    }
    break;
  }

  while (1) {
    printf("终点站：");
    if (!read_line(f.destination, sizeof(f.destination))) {
      return;
    }
    if (f.destination[0] == '\0') {
      printf(">> 终点站不能为空，请重新输入。\n");
      continue;
    }
    if (strcmp(f.origin, f.destination) == 0) {
      printf(">> 起始站与终点站不能相同，请重新输入。\n");
      continue;
    }
    break;
  }
  while (1) {
    printf("飞机号：");
    if (!read_line(f.plane_nob, sizeof(f.plane_nob))) {
      return;
    }
    if (f.plane_nob[0] == '\0') {
      printf(">> 飞机号不能为空，请重新输入。\n");
      continue;
    }
    break;
  }
  while (1) {
    printf("起飞时间：");
    if (!read_line(f.takeoff_time, sizeof(f.takeoff_time))) {
      return;
    }
    if (!parse_time(f.takeoff_time, &time_t)) {
      printf(">> 时间格式错误，请按 HH:MM 输入（例：08:00、19:10）。\n");
      continue;
    }
    break;
  }
  while (1) {
    printf("降落时间：");
    if (!read_line(f.land_time, sizeof(f.land_time))) {
      return;
    }
    if (!parse_time(f.land_time, &time_l)) {
      printf(">> 时间格式错误，请按 HH:MM 输入。\n");
      continue;
    }
    if (time_l == time_t) {
      printf(">> 降落时间不能与起飞时间相同，请重新输入。\n");
      continue;
    }
    duration = calc_duration(f.takeoff_time, f.land_time);
    if (duration <= 0) {
      printf(">> 飞行时间计算异常，请重新输入降落时间。\n");
      continue;
    }
    break;
  }
  f.duration = duration;
  printf("   （系统自动计算飞行时间：%d 分钟，约 %d 小时 %d 分钟）\n",
         duration, duration / 60, duration % 60);
  while (1) {
    printf("乘员定额（正整数，如 180）：");
    if (!read_line(buf, sizeof(buf))) {
      return;
    }
    if (sscanf(buf, "%d", &capacity) != 1 || capacity <= 0) {
      printf(">> 乘员定额必须是大于 0 的整数，请重新输入。\n");
      continue;
    }
    break;
  }
  f.capacity = capacity;

  while (1) {
    printf("余票量（0 ~ %d，0 表示满舱）：", capacity);
    if (!read_line(buf, sizeof(buf))) {
      return;
    }
    if (sscanf(buf, "%d", &rem_ticket) != 1) {
      printf(">> 请输入整数。\n");
      continue;
    }
    if (rem_ticket < 0 || rem_ticket > capacity) {
      printf(">> 余票量必须在 0 ~ %d 之间（不能超过乘员定额）。\n", capacity);
      continue;
    }
    break;
  }
  f.rem_ticket = rem_ticket;

  while (1) {
    printf("状态（直接回车 = 正常，或填写暂停原因，如 暴雨天气暂停）：");
    if (!read_line(status, sizeof(status))) {
      return;
    }
    if ((int)strlen(status) >= (int)sizeof(f.status)) {
      printf(">> 状态内容过长，请精简后重新输入。\n");
      continue;
    }
    break;
  }
  if (status[0] == '\0') {
    strcpy(f.status, "正常");
  } else {
    strcpy(f.status, status);
  }

  flights[flight_cont] = f;
  flight_cont++;

  printf("\n录入成功！当前共有 %d 条航班。\n", flight_cont);
  print_header();
  print_flight(flight_cont - 1);
  if (f.rem_ticket == 0) {
    printf("（提示：该航班余票为 0，已处于满舱状态）\n");
  }
}

void browse_flight(void) {
  int i;
  int normal_cnt = 0; /* 正常航线数 */
  int pause_cnt = 0;  /* 暂停航线数 */
  int full_cnt = 0;   /* 满舱航线数 */
  int ticket_sum = 0; /* 总余票数 */

  printf("\n================ 航班信息浏览 ================\n");

  if (flight_cont == 0) {
    printf("当前系统内没有任何航班信息，请先通过菜单 1 录入。\n");
    return;
  }

  print_header();
  for (i = 0; i < flight_cont; i++) {
    print_flight(i);

    if (strcmp(flights[i].status, "正常") == 0) {
      normal_cnt++;
    } else {
      pause_cnt++;
    }
    if (flights[i].rem_ticket == 0) {
      full_cnt++;
    }
    ticket_sum += flights[i].rem_ticket;
  }

  printf("-----------------------------------------------------------"
         "-------------------\n");
  printf("共 %d 条航班：正常 %d 条，暂停 %d 条；其中满舱 %d 条，总余票 %d 张。\n",
         flight_cont, normal_cnt, pause_cnt, full_cnt, ticket_sum);
  if (pause_cnt > 0) {
    printf("提示：状态不是“正常”的航线已暂停，可通过菜单 4 恢复。\n");
  }
}
