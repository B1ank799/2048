# C 2048

一个用 C11 编写的 2048 练习项目，包含控制台版本和基于 SDL2 的图形版本。

## 功能

- 5×5 棋盘和随机生成 `2`/`4`
- 上下左右移动与单次合并
- 传统 2048 累计计分
- 有效移动后生成新方块
- 无法继续移动时结束游戏
- SDL2 图形界面、方向键/WASD 操作
- 按方块数值显示经典配色和不同字号
- 字体资源随图形程序一起分发

## 项目结构

```text
.
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.c              # 控制台入口
│   ├── main_gui.c          # 图形版入口
│   ├── map.c / map.h       # 棋盘状态与游戏规则
│   └── ui_sdl.c / ui_sdl.h # SDL2 输入、绘制和窗口生命周期
└── assets/fonts/           # 图形版使用的字体和许可证
```

核心游戏规则与图形界面分离。`src/map.c` 不依赖 SDL2，因此同一套规则可以同时供控制台版和图形版使用。

## 依赖

控制台版仅需要：

- C11 编译器
- CMake 3.16 或更高版本

图形版还需要：

- SDL2
- SDL2_ttf
- pkg-config

Arch Linux：

```sh
sudo pacman -S --needed base-devel cmake pkgconf sdl2 sdl2_ttf
```

Debian/Ubuntu：

```sh
sudo apt install build-essential cmake pkg-config libsdl2-dev libsdl2-ttf-dev
```

## 构建

配置并编译两个版本：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

生成的程序和资源目录：

```text
build/
├── 2048-console
├── 2048-gui
└── assets/fonts/
```

运行控制台版：

```sh
./build/2048-console
```

运行图形版：

```sh
./build/2048-gui
```

CMake 会在每次编译图形版后把 `assets/` 复制到可执行文件旁边。图形程序通过 `SDL_GetBasePath()` 定位资源，因此可以从其他工作目录启动。

## 构建选项

只构建控制台版，不检查 SDL2 依赖：

```sh
cmake -S . -B build -DBUILD_GUI_VERSION=OFF
cmake --build build
```

只构建图形版：

```sh
cmake -S . -B build -DBUILD_CONSOLE_VERSION=OFF
cmake --build build
```

关闭项目添加的严格编译警告：

```sh
cmake -S . -B build -DENABLE_WARNINGS=OFF
```

## 操作

控制台版：

```text
w：上   a：左   s：下   d：右   q：退出
```

图形版：

```text
方向键或 WASD：移动
Esc 或 Q：退出
```

控制台版每输入一个字符后需要按回车。

## 计分规则

每次合并获得合并后数字的分数：

```text
2 + 2   → 4   增加 4 分
4 + 4   → 8   增加 8 分
8 + 8   → 16  增加 16 分
```

随机生成方块不增加分数。同一次移动中产生的方块不会立即参与下一次合并。

## 字体资源

图形版包含：

```text
assets/fonts/NotoSans-Regular.ttf
assets/fonts/LICENSE.txt
```

发布图形版时需要保留 `assets/` 目录及其内容。字体许可证来自当前系统 `noto-fonts` 包，为 Apache License 2.0。

## 当前限制

- 尚未实现合成 `2048` 后的胜利提示
- 游戏结束目前通过窗口标题提示
- 尚无重新开始、合并动画和音效
