# AI 使用与其他来源记录

## 1. 团队分工

| 成员 | 负责内容 |
|---|---|
| 杨雨轩 | **SeatChart**（`SeatChart.h`、`SeatChart.cpp`）：座位表的动态数组、`book` / `cancel` 的范围与状态校验及对 `Seat` 的委托、统计与显示、`save` / `load`、禁止拷贝 |
| 王梓涵 | **Seat**（`Seat.h`、`Seat.cpp`）和 **main**（`main.cpp`）：单个座位的状态与 `reserve` / `cancel`；菜单循环、输入校验、异常捕获与退出清理 |

## 2. AI 使用情况

本项目使用的 AI 工具是 **DeepSeek Harness（DeepSeek 模型）**。AI 在以下范围内提供了辅助：

1. **标准库用法**：`<fstream>`、`<iomanip>`、`<stdexcept>`（具体代码位置见 2.1）；
2. **输入规范化代码**：`readRowCol(int&, int&)` 和 `main()` 的菜单输入处理（具体见 2.1）；
3. **booking.exe 制作**：编译命令、Dev-C++ 工程配置与可执行文件打包的协助；
4. **9 组测试**：黑盒测试用例、期望输出与自动测试脚本 `tests/run_tests.py`；
5. **演示幻灯片**：`docs/SeatBooking_演示幻灯片.pptx` 的制作与排版。
6. **READEME**
7. **AI_USE**

### 2.1由 AI 辅助的代码

| 头文件 / 能力 | 文件与函数 | 具体用法 |
|---|---|---|
| `<fstream>` | `SeatChart.cpp`：`SeatChart::save(const std::string&) const` | 用 `std::ofstream` 打开并写入 `rows`、`cols`、每个座位的 0/1 状态和预订人姓名；写入失败返回 `false` |
| `<fstream>` | `SeatChart.cpp`：`SeatChart::load(const std::string&)` | 用 `std::ifstream` 打开并读取 `rows`/`cols`、座位状态和姓名；读取失败或文件截断时返回 `nullptr` |
| `<iomanip>` | `SeatChart.cpp`：`SeatChart::printChart() const` | 用 `std::setw(3)` 对齐列号、行号和座位字符 |
| `<iomanip>` | `SeatChart.cpp`：`SeatChart::printStatistics() const` | 用 `std::fixed` + `std::setprecision(2)` 输出占用率（保留两位小数） |
| `<iomanip>` | `SeatChart.cpp`：`SeatChart::printAvailableSeats() const` | 用 `std::setw(2)` 对齐每行的行号 |
| `<stdexcept>` | `SeatChart.cpp`：`SeatChart::SeatChart(int rows, int cols)` | 尺寸非法时 `throw std::invalid_argument("rows and columns must be between 1 and 50")` |
| `<stdexcept>` | `SeatChart.cpp`：`SeatChart::load(const std::string&)` | 用 `try` / `catch (const std::invalid_argument&)` 处理读取到的非法尺寸；失败返回 `nullptr` |
| `<stdexcept>` | `main.cpp`：`main()` | 用 `catch (const std::exception& e)` 捕获 `SeatChart` 构造函数抛出的异常，并输出 `e.what()` |
| 输入规范化 | `main.cpp`：`readRowCol(int& row, int& col)` | 用 `std::cin >> row >> col` 读入两个整数；读取失败时执行 `std::cin.clear()`、`std::cin.ignore(10000, '\n')` 并返回 `false`；读取成功后执行 `std::cin.ignore(10000, '\n')` 丢弃行尾 |
| 输入规范化 | `main.cpp`：`main()` | 菜单输入 `std::cin >> choice`：遇到 `std::cin.eof()` 正常退出；读取失败时 `std::cin.clear()` + `std::cin.ignore(10000, '\n')` 后提示重输；读取成功后 `std::cin.ignore(10000, '\n')` 清理行尾；`case 2`/`case 6` 与 `case 4`/`case 5` 中用 `std::getline` 读取文件名/含空格的姓名 |

### 2.2 参与人员与检查方式

| 团队成员 | 任务 / 文件 | 使用的 AI 帮助 | 如何检查 / 验证 |
|---|---|---|---|
| 杨雨轩 | `SeatChart.h`、`SeatChart.cpp` | 协助 `<stdexcept>`（`SeatChart::SeatChart` 的 `throw`、`SeatChart::load` 的 `catch`）、`<iomanip>`（`printChart` / `printStatistics` / `printAvailableSeats`）、`<fstream>`（`SeatChart::save` / `SeatChart::load`） | 参与编译与运行，检查预订、取消、统计、保存/加载；核对测试结果 |
| 王梓涵 | `Seat.h`、`Seat.cpp`、`main.cpp` | 协助输入规范化（`readRowCol(int&, int&)`、`main()` 中的菜单输入、`EOF` 判断与 `std::getline`）以及 `<stdexcept>`（`main()` 的 `catch`） | 参与编译与运行，检查菜单、输入校验与交互流程；核对测试结果 |
| 团队共同 | `build/booking.exe` 的构建与打包 | 协助给出编译命令、Dev-C++ 项目配置与打包步骤 | 使用 g++ 9.2.0（TDM-GCC）以 `-std=c++11 -Wall -Wextra -pedantic -O2` 实际编译，0 警告；从源码重新构建后运行 9 组测试全部通过 |
| 团队共同 | `tests/`：9 组测试用例与 `run_tests.py` | 协助编写用例、期望输出与测试脚本 | 运行 `python tests/run_tests.py`：`9 passed, 0 failed`；另做边界检查（损坏/截断文件、CRLF 文件、空姓名、负坐标、EOF 等） |
| 团队共同 | `docs/SeatBooking_演示幻灯片.pptx` | 协助制作与排版 | 渲染逐页检查；两人试讲并核对内容 |

## 3. 使用的第三方库与工具

- **第三方库：无。**
- 项目仅使用 **C++11 标准库**头文件：`<iostream>`、`<string>`、`<fstream>`、`<iomanip>`、`<stdexcept>`。
- 测试脚本仅使用 **Python 标准库**（`os`、`shutil`、`subprocess`、`sys`、`tempfile`）。
- 开发工具：Dev-C++ 6.3 自带的 TDM-GCC 9.2.0（`g++` 9.2.0），Windows；无图形界面库，无网络依赖。
- 外部代码：未从互联网或其他项目复制代码。

## 4. 验证记录

1. 编译：`g++ 9.2.0`，`-std=c++11 -Wall -Wextra -pedantic -O2`，`0 errors, 0 warnings`。
2. 测试：`python tests/run_tests.py` → `9 passed, 0 failed`；另有手动边界检查（损坏文件、空姓名、越界坐标、输入结束等）。
3. 可执行文件：`build/booking.exe`（约 3.15 MB），完全离线运行。
4. 对 2.1 中 AI 辅助的代码逐项验证：`SeatChart::save` / `SeatChart::load` 由测试 06 / 08 及截断、CRLF 文件、51×51 非法尺寸等手工检查覆盖；`printChart` / `printStatistics` / `printAvailableSeats` 由测试 01 / 03 / 04 覆盖；`SeatChart::SeatChart` 的异常、`SeatChart::load` 的 `catch` 和 `main()` 的 `catch` 通过非法尺寸输入验证；`readRowCol` 与 `main()` 的菜单输入处理由测试 05 覆盖。