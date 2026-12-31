# 数据结构课程设计——吃豆人游戏（Pacman）

本项目是 2026-2027-1 数据结构课程设计大作业的**作业二：数据结构吃豆人**。程序基于课程提供的 C 语言控制台框架，在 Windows 下用 C11 实现，完整完成了链表豆子管理、循环队列与图 BFS 幽灵追踪、顺序表排行榜排序和二叉树技能树统计。

## 功能完成情况

| 功能模块 | 数据结构 | 主要操作 | 核心函数 |
| --- | --- | --- | --- |
| 豆子管理 | 单链表 | 初始化、头部插入、按坐标删除、计数、释放 | `LinkedList_init`、`LinkedList_insert`、`LinkedList_remove`、`LinkedList_free` |
| 幽灵追踪 | 循环队列、图 | 判空、判满、入队、出队、BFS、前驱回溯 | `queue_*`、`graph_bfs`、`bfs_core`、`backtrack_path`、`ghost_move` |
| 排行榜 | 顺序表、快速排序 | 记录玩家、按分数降序排序、同分按姓名排序、排行榜输出 | `sort`、`leaderboard_ui` |
| 技能树 | 二叉树 | 创建节点、先序遍历、节点总数、深度、叶子数 | `BinaryTree_*`、`binarytree_ui` |

另外完成了控制台界面和游戏逻辑增强：

- 支持 WASD 和方向键移动、P 暂停、Q 或 Esc 退出；
- 每吃一颗豆子加 10 分，地图、链表和计数保持同步；
- 碰撞后生命减一，重置角色位置并给予短暂无敌时间，避免同一格连续扣命；
- 每帧使用显示地图副本叠加角色，修复幽灵经过豆子时抹掉豆子的原骨架缺陷；
- 提供 `--test` 自动测试和 `--demo` 可复现输出，便于验收与生成报告图。

## 项目结构

```text
homework4-pacman/
├─ src/
│  └─ pacman.c                   完整 C 源代码（922 行，无注释提交版）
├─ doc/
│  ├─ 数据结构课程设计报告.docx   按官方模板完成的实验报告
│  ├─ 数据结构课程设计报告.pdf    报告只读预览
│  ├─ figures/                   程序输出渲染图
│  ├─ outputs/                   自测与演示的原始文本输出
│  └─ 答辩与演示提纲.md           视频/现场答辩讲稿与常见问答
├─ tools/
│  ├─ report_template.docx       官方报告模板留存
│  ├─ build_report.py            由模板生成报告的脚本
│  └─ render_terminal.py         将真实程序输出渲染为结果图
├─ tests/                       预留测试目录
├─ build.bat                     Windows 编译脚本
├─ run.bat                       Windows 运行脚本
└─ README.md
```

## 编译与运行

环境要求：Windows 10/11 64 位、MinGW-w64 GCC。项目已在 GCC 8.1.0 和 Dev-C++ 自带 GCC 4.9.2 下以 C11 验证通过，编译零警告。

在项目根目录执行：

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\pacman.c -o build\pacman.exe
.\build\pacman.exe
```

也可以使用批处理脚本（需要 `gcc` 在 PATH 中）：

```powershell
.\build.bat
.\run.bat
```

课程环境也可以直接用 Dev-C++ 打开 `src\pacman.c` 编译运行。注意程序使用 `<windows.h>` 与 Windows 控制台 API，应在 Windows 控制台环境编译。

### 操作方式

| 按键 | 功能 |
| --- | --- |
| W / A / S / D 或方向键 | 上 / 左 / 下 / 右移动吃豆人 |
| P | 暂停或继续 |
| Q / Esc | 退出游戏 |

## 自动测试

```powershell
.\build\pacman.exe --test
```

最终结果：

```text
Self-test: 57 checks, 0 failed
```

测试覆盖循环队列回绕与容量、排行榜同分规则、链表头插/中间删除/头尾删除、空树与退化二叉树、BFS 可达性、最短路径长度和路径合法性、全部 218 颗豆子可达、吃豆状态同步、四个幽灵出生点合法性、四个幽灵均沿 BFS 路径追到吃豆人，以及碰撞扣命、重生重置和生命耗尽结束等场景。

## 可复现演示

```powershell
.\build\pacman.exe --demo start
.\build\pacman.exe --demo play
.\build\pacman.exe --demo leaderboard
.\build\pacman.exe --demo skilltree
```

## 运行结果

![游戏初始界面](doc/figures/fig1_game_start.png)

![吃豆后的游戏界面](doc/figures/fig2_game_play.png)

![排行榜](doc/figures/fig3_leaderboard.png)

![技能树](doc/figures/fig4_skilltree.png)

## 提交前检查

1. 在报告封面的“专业、班级、姓名、学号”处填写个人信息；
2. 确认最终选的答辩方式：线上/线下答辩通过微信或钉钉与老师预约，视频答辩则将讲解视频作为智慧树附件上传；
3. 将本仓库地址提交到智慧树，若使用其他分支请在提交说明中注明分支；
4. 建议按 `doc\答辩与演示提纲.md` 录制 4～5 分钟讲解视频或准备现场答辩；
5. 截止时间为 **2027-01-05 23:59:00**，请勿迟交。
