#include <stdio.h>
#include <string.h>
#include "flight.h"

/* 成员 D：修改/暂停/恢复航线（#6），删除航线（#7）
   约定：status 正常存 "正常"，暂停存原因；余票 0 为满舱 */

static void show_all(void) {
    print_header();
    for (int i = 0; i < flight_cont; i++) print_flight(i);
}

/* 列出全部航班，输入航班号找到下标，找不到返回 -1 */
static int locate(const char *action) {
    if (flight_cont == 0) { printf("暂无航班。\n"); return -1; }
    show_all();
    char no[16];
    printf("请输入要%s的航班号（输 0 返回）: ", action);
    if (scanf("%15s", no) != 1 || strcmp(no, "0") == 0) return -1;
    int idx = find_flight(no);
    if (idx < 0) printf("未找到航班 %s\n", no);
    return idx;
}

/* 时间转分钟，格式不对返回 -1 */
static int to_min(const char *s) {
    int h, m;
    if (sscanf(s, "%2d:%2d", &h, &m) != 2) return -1;
    if (h < 0 || h > 23 || m < 0 || m > 59) return -1;
    return h * 60 + m;
}

void change_flight(void) {
    int idx = locate("修改");
    if (idx < 0) return;
    while (1) {
        print_header();
        print_flight(idx);
        printf("\n1.改时间 2.改航线/飞机号 3.改定额/余票 4.暂停 5.恢复 0.返回\n请选择: ");
        int choice;
        if (scanf("%d", &choice) != 1) return;
        if (choice == 0) return;
        if (choice == 1) {
            char takeoff[16], land[16];
            printf("新的起飞时间（如 08:00）: ");
            scanf("%15s", takeoff);
            printf("新的降落时间（如 10:15）: ");
            scanf("%15s", land);
            int t = to_min(takeoff), l = to_min(land);
            if (t < 0 || l < 0) { printf("时间格式不对，未修改。\n"); continue; }
            strcpy(flights[idx].takeoff_time, takeoff);
            strcpy(flights[idx].land_time, land);
            flights[idx].duration = (l - t + 1440) % 1440;
            printf("修改成功，飞行 %d 分钟。\n", flights[idx].duration);
        } else if (choice == 2) {
            char origin[32], dest[32], plane[16];
            printf("新的起始站: "); scanf("%31s", origin);
            printf("新的终点站: "); scanf("%31s", dest);
            if (strcmp(origin, dest) == 0) { printf("起终点不能相同。\n"); continue; }
            printf("新的飞机号（如 B-2445）: "); scanf("%15s", plane);
            strcpy(flights[idx].origin, origin);
            strcpy(flights[idx].destination, dest);
            strcpy(flights[idx].plane_nob, plane);
            printf("修改成功。\n");
        } else if (choice == 3) {
            int capacity, rem;
            printf("新的乘员定额（-1 不改）: "); scanf("%d", &capacity);
            if (capacity > 0) flights[idx].capacity = capacity;
            printf("新的余票量（0 为满舱）: "); scanf("%d", &rem);
            if (rem < 0 || rem > flights[idx].capacity) {
                printf("余票应在 0 到 %d 之间，未修改。\n", flights[idx].capacity);
                continue;
            }
            flights[idx].rem_ticket = rem;
            printf("修改成功。\n");
        } else if (choice == 4) {
            printf("1.强对流天气暂停 2.暴雨天气暂停 3.大雾天气暂停 4.手动输入\n请选择: ");
            int c; scanf("%d", &c);
            if (c == 1) strcpy(flights[idx].status, "强对流天气暂停");
            else if (c == 2) strcpy(flights[idx].status, "暴雨天气暂停");
            else if (c == 3) strcpy(flights[idx].status, "大雾天气暂停");
            else if (c == 4) {
                char reason[32];
                printf("请输入暂停原因（不带空格）: ");
                scanf("%31s", reason);
                strcpy(flights[idx].status, reason);
            } else { printf("无效选项。\n"); continue; }
            printf("航线已暂停：%s\n", flights[idx].status);
        } else if (choice == 5) {
            if (strcmp(flights[idx].status, "正常") == 0) {
                printf("该航线本来就是正常状态。\n");
            } else {
                strcpy(flights[idx].status, "正常");
                printf("航线已恢复正常。\n");
            }
        } else {
            printf("无效选项，请输入 0~5。\n");
        }
    }
}

void del_flight(void) {
    int idx = locate("删除");
    if (idx < 0) return;
    char no[16];
    strcpy(no, flights[idx].flight_nob);
    print_header();
    print_flight(idx);
    int confirm;
    printf("确认删除航班 %s 吗？（1 确认 / 0 取消）: ", no);
    if (scanf("%d", &confirm) != 1 || confirm != 1) {
        printf("已取消删除。\n");
        return;
    }
    for (int i = idx; i < flight_cont - 1; i++) flights[i] = flights[i + 1];
    flight_cont--;
    printf("航班 %s 已删除，其余航班如下（共 %d 条）:\n", no, flight_cont);
    if (flight_cont == 0) printf("暂无航班。\n");
    else show_all(); /* B 的 browse_flight 还是空函数，先自己展示 */
}
