# 🎮 Bounce Ball

**一个用 60 × 23 个字符画出来的控制台弹球游戏** · C / Windows

![Platform](https://img.shields.io/badge/platform-Windows-0078D4?logo=windows&logoColor=white)
![Language](https://img.shields.io/badge/language-C99-00599C?logo=c&logoColor=white)
[![License](https://img.shields.io/badge/license-MIT-3DA639)](LICENSE)
[![Code size](https://img.shields.io/badge/code-501%20lines-lightgrey)](bounce_ball.c)

没有图形库、没有第三方依赖，整个游戏就是一块 `char[23][61]` —— 每帧把边框、砖块、挡板和球写进这张字符表，再一次性盖到屏幕上。

<p align="center">
  <img src="assets/gameplay.png" width="720" alt="游戏画面：4 排砖块、挡板与飞行中的小球">
</p>

## 📖 简介

挡板弹球：小球在画面中飞行，撞到左右墙和顶边反弹；玩家用方向键或 A / D 移动挡板接球，接住一次加一分，同时球速提高一档。顶部 4 × 6 共 24 块砖，打光即通关。

写这个项目的目的是把 C 语言里散落的知识点串成一个能跑的东西：二维数组、指针传参、结构化的循环、宏、以及 Windows 控制台 API。

整个程序是**单一翻译单元（single translation unit）**：501 行全部写在 `bounce_ball.c` 一个文件里，没有拆成多个模块、没有自己的头文件、也没有额外的 `.c` 需要一起编译。除了 `stdio.h`、`windows.h`、`conio.h`、`time.h` 这四个系统头文件，它不依赖任何东西。

## ✨ 特性

- 🧱 **字符画布**：`char canvas[23][61]`，宽 60 列、高 23 行，第 61 格留给 `'\0'`
- 🖥️ **不闪屏重绘**：不清屏，`SetConsoleCursorPosition` 把光标移回 `(0,0)`，用新画面直接覆盖旧画面
- ⚡ **分轴碰撞**：水平、垂直各判一次，只反法向不反切向；撞到砖角时两轴同时反
- 🎯 **无粘滞操作**：用 `GetAsyncKeyState` 读按键的物理状态，而不是读输入缓冲区，按下即动、松开即停
- ⏱️ **固定帧率、独立球速**：`Sleep(16)` 决定刷新率，`ballRefresh` 决定小球每几帧走一格，两个参数互不干扰
- 📈 **三档难度**：每接 2 球减 1 帧间隔，最快 2 帧一格
- 🗂️ **三个页面**：主页面 → 游戏页 → 结算框，空格重开、Q 退出

## 🚀 运行

只支持 **Windows**（依赖 `conio.h` 与 `windows.h`），用 Visual Studio 编译运行。

1. 打开 Visual Studio，新建「空项目」
2. 右键「源文件」→ 添加 → 现有项 → 选择 `bounce_ball.c`
3. 按 `F5`

`.c` 后缀会按 C 语言编译，不需要改后缀。

如果项目模板启用了预编译头，会报 `C1010`：右键 `bounce_ball.c` → 属性 → 配置属性 → C/C++ → 预编译头 → 选「不使用预编译头」。

> 源码含中文注释，建议保存为 **UTF-8（with BOM）**：GBK 文件直接上传到 GitHub，注释会显示成乱码；带 BOM 则 MSVC 能正确识别。
> 若控制台窗口过小，画面会换行错位——把它拉大到至少 62 列 × 25 行。

## 🕹️ 操作

| 按键 | 作用 |
| --- | --- |
| `A` / `←` | 挡板左移 |
| `D` / `→` | 挡板右移 |
| `Space` | 开始游戏 / 结算后重开 |
| `Q` / `Esc` | 退出 |

## 🖼️ 画面

| 主页面 | 结算页面 |
| :---: | :---: |
| <img src="assets/menu.png" width="430" alt="主页面"> | <img src="assets/gameover.png" width="430" alt="结算页面"> |
| 空格开始，Q / Esc 退出 | 在游戏画面上叠一个框，背后保留最后一帧 |

## 🔧 实现要点

### 1. 一帧就是一张字符表

每帧的顺序固定为：清空 → 边框 → 状态栏 → 砖块 → 挡板 → 小球 → 输出。最后一行不带换行符，否则控制台会整体上滚一格，画面看起来一直在往上跳。

```c
for (int y = 0; y < 23; y++)
{
    canvas[y][60] = '\0';
    printf("%s\n", canvas[y]);
}
```

### 2. 反弹是"只反法向"

撞墙时垂直于墙面的速度分量反号，平行墙面的分量不变。落到只有水平、垂直两种墙面时，公式退化成"某一个分量乘 −1"：

```c
if (yRecord + ySpeed == 1)                              /* 顶边 */
    ySpeed = -ySpeed;
if (xRecord + xSpeed == 0 || xRecord + xSpeed == 59)    /* 左右墙 */
    xSpeed = -xSpeed;

yRecord += ySpeed;   /* 判定全部做完才移动，撞了也不会重叠 */
xRecord += xSpeed;
```

两个轴分开判还有一个好处：球斜着撞到砖块角上时，两次判定都会触发，两个分量一起反——这正是真实弹球该有的表现。

### 3. 画和判的先后就是逻辑

碰撞没有单独的判定层，直接读画布上那一格是什么字符：`'#'` 是墙、`'='` 是挡板、`'*'` 是砖。代价是**绘制必须先于判定**，否则查到的是上一帧的世界，小球会从挡板中间穿过去。

### 4. 速度靠帧计数，不靠步长

坐标永远是整数，一步只走一格。"每几帧走一格"用计数器实现，改速度只改计数：

```c
ballTick++;
if (ballTick >= ballRefresh)
{
    ballTick = 0;
    /* 撞墙 → 撞砖 → 撞板 → 移动一格 */
}
```

这样调难度时球变快，而挡板响应、画面刷新率都不受影响。

## 📁 项目结构

```
.
├── bounce_ball.c    # 全部实现
├── assets/          # README 配图
├── README.md
└── LICENSE
```

## ⚠️ 已知限制

- **帧率**：`Sleep(16)` 在 Windows 上的实际间隔约 31 ms（系统计时器精度为 15.6 ms，会向上取整），所以实际约 32 帧/秒。若要严格 60 帧，可在 `main` 开头调用 `timeBeginPeriod(1)`，退出前 `timeEndPeriod(1)`。
- **随机方向**：MSVC 的 `rand()` 低 1 位与种子近似线性相关，连续两次启动可能得到同一方向。改用 `GetTickCount()` 混合后取位可以消除这个规律。
- **仅 Windows**：`conio.h`、`windows.h` 与 `_getch` 都不可移植。要做跨平台，得把读键和光标定位换成 `termios` / ANSI 转义序列。

## 📄 License

[MIT](LICENSE) © 2026 MatsuriAzuma
