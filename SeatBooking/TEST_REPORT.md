# Seat Booking 测试报告

- 测试对象：`build/booking.exe`（g++ 9.2.0，`-std=c++11 -Wall -Wextra -pedantic -O2`，编译无警告）
- 测试方式：黑盒测试，通过标准输入依次输入菜单操作，比较程序输出（stdout）与错误输出（stderr）
- 自动脚本：`python tests/run_tests.py`（期望输出文件在 `tests/cases/*.out`、`*.err`）
- 运行结果：**9 passed, 0 failed**

## 测试用例与结果

| # | 类型 | 操作 / 场景 | 起始状态 | 输入要点 | 预期结果 | 实际结果 | 结论 |
|---|---|---|---|---|---|---|---|
| 1 | Normal | 初始化 / 显示 | 无座位表 | 菜单 1：创建 3 行 4 列；菜单 3 显示 | 12 个座位全部可用；Booked 0，Available 12，Occupancy 0.00%；无预订 | 完全一致 | Pass |
| 2 | Normal | 预订并查询 | 2×3 空表 | 订 (1,2) Alice；订 (2,2) `Bob Bob`；菜单 3 | 两次均成功；图中 (1,2)(2,2) 为 X；Booked 2，Available 4，Occupancy 33.33%；预订列表含两个姓名 | 完全一致 | Pass |
| 3 | Boundary | 订满后再次预订已占座位 | 1×2 空表 | 订 (1,1) Alice；订 (1,2) Bob；再订 (1,1) Carol；菜单 3 | 前两次成功；第三次：`Error: seat (1, 1) is already booked by Alice.`，状态不变；Booked 2，Available 0，Occupancy 100.00% | 完全一致 | Pass |
| 4 | Invalid | 越界座位 / 取消未预订座位 | 2×2 空表 | 订 (0,1) Alice；订 (3,1) Bob；取消 (1,1) Alice；菜单 3 | 三次操作均被拒绝（`out of range` / `not booked`）；Booked 0，Available 4 | 完全一致 | Pass |
| 5 | Invalid | 非法菜单/尺寸/坐标输入 | 无 | 菜单输入 `abc`；菜单 1 输入 `0 3`；菜单输入 `99`；菜单 1 输入 `2 2`；菜单 4 输入 `x y`；菜单 0 | `abc`：`Error: please enter a number.`；`0 3`：`Error: rows and columns must be between 1 and 50.`；`99`：`Error: unknown choice.`；`x y`：`Error: invalid seat input.`；程序不崩溃，正常退出 | 完全一致 | Pass |
| 6 | Normal | Save, restart, reload | 2×3 空表 | 会话 A：订 (1,2) Alice、订 (2,2) `Bob Bob` → 菜单 6 保存 `saved_test.txt` → 退出；会话 B（新进程）：菜单 2 加载 `saved_test.txt` → 菜单 3 | 加载成功；恢复 2 个预订（姓名含空格）；Booked 2，Available 4，Occupancy 33.33%；座位图与预订列表完全一致 | 完全一致 | Pass |
| 7 | Normal | 取消预订（含姓名校验） | 2×3 空表 | 订 (1,3) Alice；订 (2,1) Bob；用 Bob 取消 (1,3)；用 Alice 取消 (1,3)；菜单 3 | 第一次取消被拒：`Error: seat (1, 3) is booked by Alice, not Bob.`；第二次成功；剩余 Bob 一条；Booked 1，Available 5，Occupancy 16.67% | 完全一致 | Pass |
| 8 | Boundary | 加载失败不破坏当前状态 | 1×1，已订 (1,1) Alice | 菜单 2 加载 `no_such_file.txt`；菜单 3 | `Error: cannot load 'no_such_file.txt'.`；原表保持不变：Booked 1，Occupancy 100.00%，(1,1) 仍为 Alice | 完全一致 | Pass |
| 9 | Normal | 重新创建座位表 | 2×2，已订 (1,1) Alice | 菜单 1 创建 1 行 3 列；菜单 3 | 旧表被替换；新表 3 个座位全部可用；Booked 0，Available 3，Occupancy 0.00% | 完全一致 | Pass |