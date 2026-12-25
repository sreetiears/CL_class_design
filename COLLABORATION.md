# 民航机场航班订票系统 —— 四人成员协作规范

> 本规范面向本小组 4 名成员，目标是用最简单、零冲突的方式完成 C 语言课程设计。本项目采用轻量化工程结构，**课程明确不需要编写测试代码**，大家把各自负责的功能跑通即可。

---

## 一、分工与文件边界（最重要）

**铁律：每人只修改自己负责的 `.c` 文件，严禁私自修改 `include/flight.h`、`src/main.c`、`Makefile` 或其他组员的文件。**

| 成员 | 负责文件 | 负责函数 | 对应任务与 Issue |
| :--- | :--- | :--- | :--- |
| **成员 A（组长）** | `include/flight.h`、`src/main.c`、`Makefile` | `init_flight`、`find_flight`、`print_header`、`print_flight`、`main` | 架构搭建（#1）、合并 PR 与最终验收（#8） |
| **成员 B** | `src/input_browse.c` | `add_flight()`、`browse_flight()` | 航班录入（#2）、航班浏览（#3） |
| **成员 C** | `src/query.c` | `query_flight()` | 多条件查询（#4）、满舱/暂停判断（#5） |
| **成员 D** | `src/manage.c` | `change_flight()`、`del_flight()` | 修改与天气暂停/恢复（#6）、删除并展示其余航班（#7） |

> 如果开发时发现确实需要修改 `include/flight.h`（例如加字段或改函数名），**先在群里联系成员 A 统一修改并合并到 `main`**，切勿在自己的分支里直接改动。

---

## 二、公共数据结构与工具速查（直接调用）

所有 `.c` 文件顶部只需 `#include "flight.h"`，即可直接使用以下全部变量和函数（**请严格核对拼写与大小写**）：

### 1. 结构体与全局变量

```c
#define MAX_FLIGHTS 50

typedef struct {
    char flight_nob[16];   // 航班号（如 "CA1001"）
    char origin[32];       // 起始站（如 "北京"）
    char destination[32];  // 终点站（如 "上海"）
    char plane_nob[16];    // 飞机号（如 "B-2445"）
    char takeoff_time[16]; // 起飞时间（如 "08:00"）
    char land_time[16];    // 降落时间（如 "10:15"）
    int duration;          // 飞行时间（单位：分钟）
    int capacity;          // 乘员定额
    int rem_ticket;        // 余票量（0 表示满舱）
    char status[32];       // 状态：正常统一存 "正常"，暂停存具体原因（如 "强对流天气暂停"）
} Flight;

extern Flight flights[MAX_FLIGHTS]; // 全局航班数组
extern int flight_cont;             // 当前航班数量（启动时已预置 5 条）
```

### 2. 可直接调用的公共函数

| 函数 | 用途 | 使用示例 |
| :--- | :--- | :--- |
| `find_flight(flight_nob)` | 按航班号查找，找到返回下标（`>= 0`），未找到返回 `-1` | `int idx = find_flight(no);` |
| `print_header()` | 打印统一的表头和分隔线 | `print_header();` |
| `print_flight(index)` | 打印 `flights[index]` 这一条航班 | `print_flight(i);` |
| `browse_flight()` | 展示全部航班（成员 D 删除航线后直接调用） | `browse_flight();` |

### 3. 预置 5 条示例航班（拉下代码即可直接跑）

| 航班号 | 起始站 | 终点站 | 飞机号 | 起飞-降落 | 飞行(分) | 定额 | 余票 | 状态 |
| :--- | :--- | :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| CA1001 | 北京 | 上海 | B-2445 | 08:00-10:15 | 135 | 180 | 45 | 正常 |
| MU2002 | 上海 | 广州 | B-6572 | 11:30-14:00 | 150 | 160 | 20 | 正常 |
| CZ3003 | 广州 | 成都 | B-9910 | 13:20-15:50 | 150 | 150 | 12 | 正常 |
| HU4004 | 北京 | 深圳 | B-5188 | 15:00-18:20 | 200 | 180 | 0 | 正常（满舱示例） |
| ZH5005 | 杭州 | 北京 | B-3021 | 19:10-21:20 | 130 | 140 | 38 | 强对流天气暂停 |

---

## 三、编码与业务约定

1. **文件编码统一为 UTF-8**（VS Code 默认即可，不要用 GBK 保存导致中文乱码）。
2. **`status` 字段约定**：
   - 正常状态**必须统一写 `"正常"`**（不能写成 `"正常运行"` 或 `"OK"`）；
   - 暂停状态直接写入原因（例如 `"暴雨天气暂停"`）；
   - 判断是否暂停：`strcmp(flights[i].status, "正常") != 0`。
3. **满舱判断约定**：`flights[i].rem_ticket == 0` 即为满舱。
4. **输入方式**：直接使用标准 `scanf` / `printf` 即可，保持简洁，不做过度封装。
5. **编译标准**：提交前必须保证本地编译 **0 error、0 warning**，且能正常跑通自己负责的菜单项。

---

## 四、Git 协作 5 步标准流程

### 第 1 步：克隆仓库（首次）或拉取最新 `main`

```bash
# 首次克隆
git clone https://github.com/sreetiears/CL_class_design.git
cd CL_class_design

# 已有仓库则先同步 main
git checkout main
git pull origin main
```

### 第 2 步：切出自己的功能分支（严禁直接在 `main` 上写代码）

分支命名格式：`feat/成员编号-功能简述`，例如：

```bash
git checkout -b feat/member-b-input-browse
# 成员 C 示例：git checkout -b feat/member-c-query
# 成员 D 示例：git checkout -b feat/member-d-manage
```

### 第 3 步：编码并本地编译运行检查

只修改自己负责的 `.c` 文件，完成后在项目根目录编译运行：

```bash
# 方式一：使用 Makefile（Windows MinGW）
mingw32-make
./flight_system.exe

# 方式二：直接使用 GCC
gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/input_browse.c src/query.c src/manage.c -o flight_system.exe
./flight_system.exe
```

确认自己负责的菜单项功能正常后，清理可执行文件：`mingw32-make clean`。

### 第 4 步：提交并推送个人分支

提交前先用 `git status` 检查，**确保只改了自己的 `.c` 文件，且没有混入 `.exe` 或 `.vscode/`**：

```bash
git status
git add src/你的文件.c
git commit -m "feat: 实现xxx功能"
git push -u origin 你的分支名
```

### 第 5 步：在 GitHub 发起 Pull Request（PR）

1. 打开仓库页面，点击 **Compare & pull request**（目标分支选 `main`）。
2. 在 PR 描述中写上关联的 Issue 编号，例如：
   - 成员 B：`Closes #2, Closes #3`
   - 成员 C：`Closes #4, Closes #5`
   - 成员 D：`Closes #6, Closes #7`
3. 通知成员 A 检查并合并，合并后对应 Issue 会自动关闭。

---

## 五、常见问题速查

| 遇到的问题 | 解决办法 |
| :--- | :--- |
| 提交前发现误把 `.exe` 加进了暂存区 | 运行 `git rm --cached flight_system.exe` 后重新提交 |
| 成员 A 更新了 `main`，我的分支落后了 | 在自己分支运行 `git pull origin main`（或 `git merge origin/main`）同步最新框架 |
| 编译提示找不到 `flight.h` | 检查是否在项目根目录编译，GCC 命令必须带 `-Iinclude` |
| 删掉航线后不知道怎么展示剩余航班 | 直接在 `del_flight()` 末尾调用 `browse_flight();` 即可 |
| 组长如何收尾验收 | 依次合并 B/C/D 的 PR → `git pull origin main` → `mingw32-make` → 按菜单 1~5 逐项走通功能即可 |
