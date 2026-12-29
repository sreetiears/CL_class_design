#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "flight.h"

/* ============================================================
 * 成员 D：src/manage.c
 * 功能：#6 修改航线 / 天气暂停 / 恢复正常
 *       #7 删除航线并展示其余航班
 * 约定（见 COLLABORATION.md）：
 *   - 只修改本文件，公共工具用 find_flight / print_header / print_flight
 *   - status 正常统一存 "正常"，暂停存具体原因
 *   - rem_ticket == 0 表示满舱
 * ============================================================ */

/* ---------- 输入小工具：吃掉残留字符，避免 scanf 死循环 ---------- */
static void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* 读一个整数，成功返回 1；输入非数字时清缓冲并返回 0 */
static int read_int(const char *prompt, int *out) {
    printf("%s", prompt);
    if (scanf("%d", out) != 1) {
        clear_input();
        printf("输入不合法，请输入数字。\n");
        return 0;
    }
    return 1;
}

/* 读一个不带空格的字符串（航班号、时间、城市等） */
static int read_word(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    char fmt[16];
    snprintf(fmt, sizeof(fmt), "%%%ds", size - 1);
    if (scanf(fmt, buf) != 1) {
        clear_input();
        return 0;
    }
    return 1;
}

/* ---------- 时间校验：必须是 HH:MM，00:00 ~ 23:59 ---------- */
static int parse_time(const char *s, int *minutes) {
    if (strlen(s) != 5 || s[2] != ':') return 0;
    for (int i = 0; i < 5; i++) {
        if (i == 2) continue;
        if (!isdigit((unsigned char)s[i])) return 0;
    }
    int hh = (s[0] - '0') * 10 + (s[1] - '0');
    int mm = (s[3] - '0') * 10 + (s[4] - '0');
    if (hh > 23 || mm > 59) return 0;
    *minutes = hh * 60 + mm;
    return 1;
}

/* 起飞/降落都合法时自动重算飞行分钟；跨午夜按次日到达算 */
static int calc_duration(const char *takeoff, const char *land) {
    int t, l;
    if (!parse_time(takeoff, &t) || !parse_time(land, &l)) return -1;
    int d = l - t;
    if (d <= 0) d += 24 * 60;
    return d;
}

static int is_paused(int idx) {
    return strcmp(flights[idx].status, "正常") != 0;
}

static void show_one(int idx, const char *title) {
    printf("%s\n", title);
    print_header();
    print_flight(idx);
    if (is_paused(idx))
        printf("提示：该航线当前处于暂停状态（%s）。\n", flights[idx].status);
    else if (flights[idx].rem_ticket == 0)
        printf("提示：该航线当前满舱（余票 0）。\n");
}

static void show_all(const char *title) {
    printf("%s（共 %d 条）\n", title, flight_cont);
    if (flight_cont == 0) {
        printf("暂无航班。\n");
        return;
    }
    print_header();
    for (int i = 0; i < flight_cont; i++) print_flight(i);
}

/* 输入航班号并定位；找不到返回 -1。先把现有航班列出来，省得盲输 */
static int locate_flight(const char *action) {
    if (flight_cont == 0) {
        printf("暂无航班，无法%s。\n", action);
        return -1;
    }
    show_all("当前全部航班");
    char no[16];
    char prompt[64];
    snprintf(prompt, sizeof(prompt), "请输入要%s的航班号（输 0 返回）: ", action);
    if (!read_word(prompt, no, sizeof(no))) return -1;
    if (strcmp(no, "0") == 0) return -1;
    int idx = find_flight(no);
    if (idx < 0) printf("未找到航班 %s，请核对航班号后重试。\n", no);
    return idx;
}

/* ---------- #6 的各个修改项，改完统一展示修改后结果 ---------- */

static void edit_time(int idx) {
    char takeoff[16], land[16];
    int tmin, lmin;
    printf("当前起飞 %s，降落 %s，飞行 %d 分钟。\n",
           flights[idx].takeoff_time, flights[idx].land_time,
           flights[idx].duration);
    if (!read_word("请输入新的起飞时间（HH:MM，如 08:00）: ", takeoff, sizeof(takeoff))) return;
    if (!parse_time(takeoff, &tmin)) {
        printf("起飞时间格式不对，应为 HH:MM（00:00~23:59），本次未修改。\n");
        return;
    }
    if (!read_word("请输入新的降落时间（HH:MM，如 10:15）: ", land, sizeof(land))) return;
    if (!parse_time(land, &lmin)) {
        printf("降落时间格式不对，应为 HH:MM（00:00~23:59），本次未修改。\n");
        return;
    }
    strcpy(flights[idx].takeoff_time, takeoff);
    strcpy(flights[idx].land_time, land);
    flights[idx].duration = calc_duration(takeoff, land);
    printf("时间修改成功，飞行时长已自动重算为 %d 分钟。\n", flights[idx].duration);
    show_one(idx, "修改后的航班信息：");
}

static void edit_route(int idx) {
    char origin[32], destination[32], plane[16];
    printf("当前航线 %s -> %s，飞机号 %s。\n",
           flights[idx].origin, flights[idx].destination, flights[idx].plane_nob);
    if (!read_word("请输入新的起始站: ", origin, sizeof(origin))) return;
    if (!read_word("请输入新的终点站: ", destination, sizeof(destination))) return;
    if (strcmp(origin, destination) == 0) {
        printf("起始站和终点站不能相同，本次未修改。\n");
        return;
    }
    if (!read_word("请输入新的飞机号（如 B-2445）: ", plane, sizeof(plane))) return;
    strcpy(flights[idx].origin, origin);
    strcpy(flights[idx].destination, destination);
    strcpy(flights[idx].plane_nob, plane);
    printf("航线信息修改成功。\n");
    show_one(idx, "修改后的航班信息：");
}

static void edit_tickets(int idx) {
    int capacity, rem;
    printf("当前乘员定额 %d，余票 %d%s。\n", flights[idx].capacity,
           flights[idx].rem_ticket,
           flights[idx].rem_ticket == 0 ? "（满舱）" : "");
    if (!read_int("请输入新的乘员定额（直接输 -1 表示不改）: ", &capacity)) return;
    if (capacity != -1) {
        if (capacity <= 0) {
            printf("乘员定额必须大于 0，本次未修改。\n");
            return;
        }
        flights[idx].capacity = capacity;
        if (flights[idx].rem_ticket > capacity)
            flights[idx].rem_ticket = capacity;
    }
    if (!read_int("请输入新的余票量（0 表示满舱）: ", &rem)) return;
    if (rem < 0 || rem > flights[idx].capacity) {
        printf("余票量不合法，应在 0 到 %d 之间，本次余票未修改。\n",
               flights[idx].capacity);
        return;
    }
    flights[idx].rem_ticket = rem;
    printf("票量修改成功%s。\n", rem == 0 ? "，该航线现为满舱" : "");
    show_one(idx, "修改后的航班信息：");
}

static void pause_flight(int idx) {
    if (is_paused(idx)) {
        printf("航线 %s 已经处于暂停状态（%s）。\n",
               flights[idx].flight_nob, flights[idx].status);
        int again;
        if (!read_int("要更新暂停原因吗？（1 更新 / 0 保持不变）: ", &again)) return;
        if (again != 1) return;
    }
    printf("请选择暂停原因：\n");
    printf("  1. 强对流天气暂停\n  2. 暴雨天气暂停\n  3. 大雾天气暂停\n");
    printf("  4. 机械故障暂停\n  5. 其他原因（手动输入）\n  0. 取消\n");
    int choice;
    if (!read_int("请选择: ", &choice)) return;
    const char *preset = NULL;
    switch (choice) {
    case 1: preset = "强对流天气暂停"; break;
    case 2: preset = "暴雨天气暂停"; break;
    case 3: preset = "大雾天气暂停"; break;
    case 4: preset = "机械故障暂停"; break;
    case 5: {
        char reason[32];
        if (!read_word("请输入暂停原因（不要带空格）: ", reason, sizeof(reason))) return;
        if (strcmp(reason, "正常") == 0) {
            printf("暂停原因不能写“正常”，本次未修改。\n");
            return;
        }
        strcpy(flights[idx].status, reason);
        printf("航线 %s 已暂停：%s\n", flights[idx].flight_nob, reason);
        show_one(idx, "修改后的航班信息：");
        return;
    }
    case 0:
        printf("已取消暂停操作。\n");
        return;
    default:
        printf("无效选项，本次未修改。\n");
        return;
    }
    strcpy(flights[idx].status, preset);
    printf("航线 %s 已暂停：%s\n", flights[idx].flight_nob, preset);
    show_one(idx, "修改后的航班信息：");
}

static void resume_flight(int idx) {
    if (!is_paused(idx)) {
        printf("航线 %s 当前已经是正常状态，无需恢复。\n", flights[idx].flight_nob);
        return;
    }
    printf("航线 %s 当前暂停原因：%s\n", flights[idx].flight_nob, flights[idx].status);
    int confirm;
    if (!read_int("确认恢复为正常吗？（1 确认 / 0 取消）: ", &confirm)) return;
    if (confirm != 1) {
        printf("已取消恢复。\n");
        return;
    }
    strcpy(flights[idx].status, "正常");
    printf("航线 %s 已恢复正常。\n", flights[idx].flight_nob);
    show_one(idx, "修改后的航班信息：");
}

/* ---------- #6 修改/暂停/恢复：可连续改同一条，改完再选下一条 ---------- */
void change_flight(void) {
    while (1) {
        int idx = locate_flight("修改");
        if (idx < 0) return;
        while (1) {
            show_one(idx, "\n当前航班信息：");
            printf("\n--- 修改菜单（航班 %s）---\n", flights[idx].flight_nob);
            printf("1. 修改起飞/降落时间（自动重算飞行时长）\n");
            printf("2. 修改起始站/终点站/飞机号\n");
            printf("3. 修改乘员定额/余票量\n");
            printf("4. 暂停航线（天气等原因）\n");
            printf("5. 恢复航线为正常\n");
            printf("6. 换一条航班修改\n");
            printf("0. 返回主菜单\n");
            int choice;
            if (!read_int("请选择修改方式: ", &choice)) continue;
            if (choice == 0) return;
            if (choice == 6) break;
            switch (choice) {
            case 1: edit_time(idx); break;
            case 2: edit_route(idx); break;
            case 3: edit_tickets(idx); break;
            case 4: pause_flight(idx); break;
            case 5: resume_flight(idx); break;
            default: printf("无效选项，请输入 0~6。\n"); break;
            }
        }
    }
}

/* ---------- #7 删除航线：二次确认，删后展示其余航班，可连续删 ---------- */
void del_flight(void) {
    while (1) {
        int idx = locate_flight("删除");
        if (idx < 0) return;
        char no[16];
        strcpy(no, flights[idx].flight_nob);
        show_one(idx, "\n将要删除的航班：");
        int confirm;
        if (!read_int("确认删除吗？删除后不可恢复（1 确认 / 0 取消）: ", &confirm))
            continue;
        if (confirm != 1) {
            printf("已取消删除航班 %s。\n", no);
        } else {
            for (int i = idx; i < flight_cont - 1; i++)
                flights[i] = flights[i + 1];
            flight_cont--;
            printf("航班 %s 已删除。\n", no);
            /* 规范要求删后调用 browse_flight() 展示其余航班；
               成员 B 的 browse_flight 尚未实现（空函数），
               这里先用公共打印工具自行展示，保证删后能看到剩余航班；
               B 完成后可改为直接调用 browse_flight()。 */
            show_all("其余航班如下");
        }
        if (flight_cont == 0) return;
        int more;
        if (!read_int("还要继续删除其他航班吗？（1 继续 / 0 返回主菜单）: ", &more))
            return;
        if (more != 1) return;
    }
}
