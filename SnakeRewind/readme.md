# SnakeRewind

## 项目介绍

SnakeRewind 是一个使用 Qt Widgets 编写的桌面贪吃蛇小游戏。蛇由定时器驱动自动移动，玩家用方向键控制方向；吃到食物后蛇身增长并获得分数，撞墙或撞到自身时游戏结束。

## 技术栈

- C++17
- Qt 5/Qt 6 Widgets
- CMake 3.16+

## 设计思路

工程将游戏规则与界面分开：`GameModel` 管理蛇、食物、分数、状态和定时移动；`GameWidget` 只负责绘制棋盘并转发键盘输入；`MainWindow` 负责组织游戏区、规则侧栏和控制按钮。模型通过 Qt 信号通知界面刷新，避免业务逻辑耦合到 UI。

棋盘采用 24×20 网格。每 130 毫秒移动一次，食物随机生成且不会落在蛇身上。方向输入禁止直接反向，以避免不合理的瞬时自撞。

## 源码结构说明

```text
SnakeRewind/
├─ CMakeLists.txt
├─ src/
│  ├─ main.cpp
│  ├─ game_model.h/.cpp       # 游戏状态与规则
│  ├─ game_widget.h/.cpp      # 游戏绘制与键盘输入
│  └─ main_window.h/.cpp      # 主窗口与侧边栏
├─ bin/                       # 构建后的 exe/pdb
├─ doc/
│  └─ coding_rules.md
└─ readme.md
```

## 运行方式

请先安装 Qt 5 或 Qt 6（包含 Widgets 组件）和 CMake，并确保 CMake 能找到 Qt。

```powershell
cd SnakeRewind
cmake -S . -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2022_64"
cmake --build build --config Release
./bin/Release/SnakeRewind.exe
```

使用单配置生成器时，可执行文件可能直接位于 `bin/SnakeRewind.exe`。进入游戏后点击“开始”，使用 ↑、↓、←、→ 控制方向。
