# Isaac

一个使用 C17 和 SDL2 实现的俯视角地牢动作游戏，玩法受 *The Binding of Isaac* 启发。

## Features

- **3 个可选角色**：`Mayi`、`Niu`、`ShuiLong`，具备不同的初始生命、移速、射速与飞行能力。
- **按种子生成的随机地牢**：前 3 层采用基于种子的程序化拓扑生成（每层 10~14 间连通房间，自动分配最远 Boss 房、宝箱房、商店、诅咒房、图书馆与隐藏房），第 4 层为终点房；支持通过 `--seed <HEX>` 复现同一地牢。
- **完整战斗与敌人体系**：20+ 普通敌人与 3 个 Boss（`Fly Duke`、`Monstro`、`Gurdy`），支持连续射击、炸弹破墙/炸隐藏门、碰撞检测与受伤无敌帧。
- **道具与协同效应（Synergies）**：包含补给、主动道具、被动道具、饰品与卡牌/药丸，以及 4 套组合协同：
  - **Triple Blood**（`MartyrBlood` + `SadOnion` 或 `CricketHead`）：三向散射泪弹
  - **Fungi Overdrive**（`LittleMushroom` + `MagicMushroom`）：获得飞行与伤害/移速/射程加成
  - **Dark Pact**（`Mark` + `Pentagram`）：获得黑心、血泪、高额伤害并触发暗影清屏
  - **Swarm Lord**（`BrotherBobby` + `HaloOfFiles`）：追加第二只反向环绕苍蝇并提升伙伴射速
- **全套手绘暗黑卡通美术与中文排版**：角色、Boss、怪物、道具、卡牌、饰品及三层无缝地砖墙门均采用统一粗墨线手绘暗黑 Q 版风格，配四向门旋转与接地阴影；界面采用开源手绘中文字体 `ZCOOLKuaiLe-Regular.ttf`（SIL OFL）与粗墨线描边渲染。
- **HUD、小地图与完整流程**：右上角探索小地图（按住 `Tab` 展开整层地图）、左侧实时属性与协同面板、`Esc` 暂停菜单、死亡重开与通关结算界面。
- **音效与可选背景音乐**：基于 `SDL2_mixer`，内置柔和合成音效（支持按 `M` 静音）；可在 `external/audio/` 放置同名 `.wav` 替换音效，或放入 `bgm_dungeon.wav` / `bgm_boss.wav` 启用自定义背景音乐。

## Controls

- `W` `A` `S` `D`：移动
- `Arrow Keys`：四向射击（支持长按连发）
- `Space`：开始游戏 / 确认角色 / 使用主动道具
- `Left` / `Right`：角色选择界面切换角色
- `E`：放置炸弹
- `Q`：使用卡牌或药丸（在终点房持有 `Cbook` 时按 `Q` 通关）
- `Tab`：按住展开完整楼层小地图
- `Esc`：暂停菜单（恢复 / 重开 / 静音 / 退出）
- `M`：切换静音

## Build

项目使用 CMake + MinGW 构建，SDL2 开发库随仓库位于 `external/` 目录。构建时 CMake 会自动准备并复制所需的 SDL2 运行时 DLL 到输出目录。

```powershell
cmake -S . -B cmake-build-debug -G Ninja
cmake --build cmake-build-debug
```

如果系统未将 CMake / Ninja / MinGW 加入全局 `PATH`，可显式指定工具路径（例如 CLion 自带工具链）：

```powershell
cmake -S . -B cmake-build-debug -G Ninja `
  -DCMAKE_MAKE_PROGRAM="<path-to>/ninja.exe" `
  -DCMAKE_C_COMPILER="<path-to>/gcc.exe"
cmake --build cmake-build-debug
```

## Run

请在项目根目录运行，以确保 `external/` 下的贴图与字体相对路径有效：

```powershell
.\cmake-build-debug\Isaac.exe
```

使用指定十六进制种子启动以复现地牢布局：

```powershell
.\cmake-build-debug\Isaac.exe --seed A3F9C2
```

## Project Structure

- `main.c`：程序入口、主循环、暂停/死亡/通关流程与 `--seed` 参数解析
- `src/assets.c` / `include/assets.h`：贴图 Surface/Texture 与字体缓存管理
- `src/audio.c` / `include/audio.h`：`SDL2_mixer` 音频初始化、合成 SFX/BGM 与静音控制
- `src/hud.c` / `include/hud.h`：小地图、实时属性面板、暂停覆盖层与通关结算界面
- `src/map.c` / `include/map.h`：程序化楼层生成、房间模板与跨房/跨层切换
- `src/player.c`、`src/entity.c`、`src/prop.c`、`src/detect.c`、`src/move.c`、`src/monster.c`、`src/boss.c`、`src/draw.c`、`src/interface.c`、`src/common.c`：核心玩法与渲染模块
- `external/`：SDL2 依赖、游戏图片（`external/image/`）与字体（`external/font/`）
