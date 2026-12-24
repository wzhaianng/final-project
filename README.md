# Seat Booking — C++ Final Project

命令行座位预订系统（选题：**Seat booking — Reserve and cancel**）。
使用 C++11，面向 Windows + g++，完全离线运行，无图形界面。

**团队分工**：杨雨轩 —— `SeatChart`；王梓涵 —— `Seat`、`main`。除 AI 辅助的少数代码片段（见 [AI_USE.md](AI_USE.md)）外，其余核心代码由两位成员完成。

## 1. 功能（6 个用户操作 + 退出）

| 菜单 | 操作 | 说明 |
|---|---|---|
| 1 | Create a new seating chart | 输入行数/列数（1–50），创建新的座位表（旧的被替换） |
| 2 | Load a seating chart from file | 从保存文件读回座位表（格式错误/文件不存在时保留当前表） |
| 3 | Show chart, statistics and available seats | 显示座位图、总座位/已订/可用数量、占用率、每行可用座位、当前预订列表（即 Search / Calculate） |
| 4 | Book a seat | 输入行、列、客人姓名；预订成功输出确认，失败给出原因（越界 / 已被预订 / 空姓名） |
| 5 | Cancel a booking | 输入行、列、客人姓名；只有预订人本人可以取消（姓名不匹配、未预订、越界都会被拒绝） |
| 6 | Save the seating chart to file | 把当前座位表保存到文本文件 |
| 0 | Exit | 退出并释放所有动态内存 |

流程示例：`1` 创建 `3 4` → `4` 预订 `1 2` `Alice` → `3` 查看 → `6` 保存 → `0` 退出；
重新启动程序后 `2` 加载该文件 → `3` 查看，预订信息完整恢复。

## 2. 两个类（题目要求）

| 类 | 职责 | 关键成员 | 所有权 / 生命周期 |
|---|---|---|---|
| `Seat` | 表示一个座位；保存位置与预订状态；提供**预订**与**取消**单座位的操作 | `row, col, booked, guest`；`reserve()`、`cancel()`、`isBooked()`、`getGuest()`、`print()` | 值对象，无动态资源；由 `SeatChart` 的数组持有，随数组创建/销毁 |
| `SeatChart` | 管理 `rows × cols` 个座位；对外提供**预订**与**取消**操作；显示、统计、保存/加载 | `rows, cols, Seat* seats`；`book()`、`cancel()`、`findSeat()`、`printChart()`、`printStatistics()`、`printAvailableSeats()`、`printBookings()`、`save()`、`load()` | **拥有** `Seat` 动态数组：构造时 `new Seat[rows*cols]`，析构时 `delete[] seats`；拷贝被 `= delete` 禁止，避免双重释放 |

**协作方式**：

```
SeatChart::book(row, col, guest)   ──范围检查──▶  Seat::reserve(guest)
SeatChart::cancel(row, col, guest) ──姓名/状态检查──▶  Seat::cancel(guest)
SeatChart::printBookings()         ──遍历──▶  Seat::print()
```

**Constructor / Ownership / Inheritance**

- **Constructor**：`SeatChart(rows, cols)` 先校验尺寸（1–50，否则抛 `std::invalid_argument`），再用 `new Seat[rows*cols]` 分配并用 `Seat(r, c)` 设置每个座位的坐标和初始状态（available）。`Seat(int r = 0, int c = 0)` 用初始化列表设置默认状态。
- **Ownership and lifetime**：`SeatChart` 独占 `Seat` 数组。`main` 中的 `chart` 指针拥有当前 `SeatChart`：创建新表时先 `delete` 旧表再接管新表，程序结束时 `delete chart`；`SeatChart` 析构函数 `delete[] seats` 释放座位数组。拷贝构造/赋值被 `= delete`，防止两个表共享同一数组。
- **Inheritance**：本设计两个类是 **has-a（组合）** 关系（座位表拥有座位）。

## 3. 文件结构

```
SeatBooking/
├── src/
│   ├── Seat.h / Seat.cpp           座位类
│   ├── SeatChart.h / SeatChart.cpp 座位表类（预订、取消、统计、存/取）
│   └── main.cpp                    菜单与命令行交互
├── tests/
│   ├── cases/*.in / *.out / *.err  9 个黑盒测试用例及期望输出
│   └── run_tests.py                自动测试脚本（Python 3，可选）
├── build/booking.exe               已编译好的 Windows 可执行文件（可用下方命令重建）
├── docs/
│   ├── SeatBooking_演示幻灯片.pptx          团队演示幻灯片
│   ├── SeatBooking_职责表.docx             职责表
│   ├── SeatBooking_个人贡献_参考稿.docx     两位成员个人贡献参考稿（每人一页）
│   └── SeatBooking_个人贡献_手写模板.docx   两位成员个人贡献手写模板（每人一页）
├── README.md                       本文件
├── TEST_REPORT.md                  测试报告（9 个用例的输入、期望、实际、结论）
└── AI_USE.md                       AI 与外部来源使用记录
```

## 4. 构建与运行

在 `SeatBooking` 目录下（Windows，Dev-C++ 自带 g++ 路径可按本机调整）：

```bat
D:\Dev-Cpp\TDM-GCC-64\bin\g++.exe -std=c++11 -Wall -Wextra -pedantic -O2 ^
    src\main.cpp src\Seat.cpp src\SeatChart.cpp -I src -o build\booking.exe
```

若 `g++` 已在 PATH 中：

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -O2 src/main.cpp src/Seat.cpp src/SeatChart.cpp -I src -o build/booking
```

运行：

```bat
build\booking.exe
```

加载示例数据：`2` → 输入 `data/demo_seats.txt` → `3` 查看。

编译环境实测：g++ 9.2.0（TDM-GCC-64，C++11），`-Wall -Wextra -pedantic` 无警告。

## 5. 保存文件格式（`save` / `load`）

纯文本，每行一个字段：

```
<rows> <cols>
<state of seat (1,1)>            0 或 1
<guest name>                     仅当上一行为 1 时出现，可含空格
<state of seat (1,2)>
...
```

座位按行优先顺序（第 1 行第 1 列 → 第 1 行第 2 列 → …）依次存放。
`data/demo_seats.txt` 是 3×4、三个预订（Alice / Bob / Chen）的示例。

## 6. 测试

`tests/cases` 中有 9 组黑盒用例（输入 `.in`、期望 stdout `.out`、期望 stderr `.err`）：

| 编号 | 类型 | 覆盖内容 |
|---|---|---|
| 01_create | Normal | 创建 3×4 表并显示（初始化） |
| 02_book | Normal | 正常预订（含带空格姓名 `Bob Bob`）并显示统计 |
| 03_book_duplicate | Boundary | 订满 1×2 后再订已占座位 → 拒绝且状态不变 |
| 04_out_of_range | Invalid | 行/列为 0 或超界、取消未预订座位 |
| 05_invalid_input | Invalid | 非数字菜单输入、非法尺寸 0×3、未知选项、非数字行列 |
| 06_save_reload | Normal | 保存 → 退出 → 重启 → 加载，预订与统计恢复 |
| 07_cancel | Normal | 姓名不符被拒；本人取消成功 |
| 08_load_failure | Boundary | 加载不存在文件失败，保留原有表 |
| 09_recreate | Normal | 重新创建表替换旧表，旧预订不残留 |

运行（需要 Python 3；脚本默认查找 `build/booking.exe`，也可传入路径）：

```bat
python tests\run_tests.py
```

期望结果：`9 passed, 0 failed`。详细记录见 [TEST_REPORT.md](TEST_REPORT.md)。

## 7. 离线可复现性

- 不依赖网络、第三方库、图形库；只用 C++ 标准库（`iostream`、`string`、`iomanip`、`stdexcept`、`fstream`）。
- 在同一目录重复运行测试脚本会得到相同结果；`06_save_reload` 在临时工作目录 `tests/_work` 中运行并在结束后清理。
- 另一个人按第 4 节命令重新编译即可重建程序并重复测试。

## 8. AI 使用与其他来源

详见 [AI_USE.md](AI_USE.md)。简要说明：AI 工具（DeepSeek Harness / DeepSeek 模型）协助了标准库用法（`<fstream>`、`<iomanip>`、`<stdexcept>`，具体涉及 `SeatChart::save` / `SeatChart::load`、`printChart` / `printStatistics` / `printAvailableSeats`、`SeatChart` 构造函数、`load` 与 `main()` 的异常捕获）以及输入规范化代码（`readRowCol` 与 `main()` 的菜单输入处理）；此外还协助了 `booking.exe` 的构建与打包、9 组测试用例与测试脚本、演示幻灯片。其余核心代码与逻辑由团队成员完成。项目不使用任何第三方库，仅依赖 C++11 标准库（测试脚本仅使用 Python 标准库）。

离线复现检查（本次）：在 `SeatBooking` 目录用 g++ 9.2.0 重新编译 `build/booking.exe` 成功，运行 `python tests/run_tests.py` 得到 `9 passed, 0 failed`；未使用网络或第三方库。
