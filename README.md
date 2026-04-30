# Isaac

一个使用 C 和 SDL2 实现的俯视角地牢动作游戏，玩法受 The Binding of Isaac 启发。项目最初完成于课程作业场景，当前仓库保留的是可独立构建和运行的游戏代码与资源。

## Features

- 3 个可选角色：`Mayi`、`Niu`、`ShuiLong`，拥有不同的初始生命、移速和能力。
- 4 张地图流程：前 3 层为战斗地图，第 4 层为结算终点房。
- 多种房间类型：起始房、普通房、奖励房、诅咒房、商店、隐藏房、图书馆、Boss 房、终点房。
- 20+ 普通敌人与 3 个 Boss：包括 `Gaper`、`Pooter`、`Spider`、`Maw`、`Host`、`Monstro`、`Fly Duke`、`Gurdy` 等。
- 完整战斗系统：八向射击、炸弹、碰撞检测、受伤无敌、怪物行为与 Boss 战。
- 道具系统：生命、金币、钥匙、炸弹补给，主动道具、被动道具、饰品与卡牌效果。
- 房间与楼层推进：开门、钥匙门、诅咒门、隐藏门、传送门与跨层切换。
- 角色选择与死亡重开流程。

## Controls

- `Space`：开始游戏 / 确认角色 / 使用主动道具
- `Left` / `Right`：切换角色
- `W` `A` `S` `D`：移动
- `Arrow Keys`：射击
- `E`：放置炸弹
- `Q`：使用卡牌

## Build

项目使用 CMake 构建，SDL2 相关开发库已随仓库放在 `external/` 目录中。

```powershell
cmake -S . -B cmake-build-debug -G Ninja
cmake --build cmake-build-debug
```

当前配置主要面向 Windows + MinGW 环境。

## Run

请从项目根目录启动程序，避免相对资源路径失效。

```powershell
cd d:\CPL\Issac_program
.\cmake-build-debug\Isaac.exe
```

游戏运行时会从以下目录读取资源：

- `external/image/`
- `external/font/`

## Project Structure

- `main.c`：程序入口与主游戏循环
- `src/`：角色、地图、怪物、绘制、碰撞和交互逻辑
- `include/`：公共头文件与静态地图/实体定义
- `external/`：SDL2 依赖与游戏资源

