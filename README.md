# Homehearth: fork by THUTA ZAW

> **This is a fork.** Homehearth was created in 2021 by a student team at Blekinge Institute of Technology (BTH) for their Big Game Project course: [Homehearth/Homehearth](https://github.com/Homehearth/Homehearth), MIT License (see `LICENSE`).
> The engine, game, server and assets are their work. **My changes are the commits on the `thuta/improvements` branch**, listed below; everything before commit `77ed6524` is the original team's.
>
> 本リポジトリはブレーキンゲ工科大学（BTH）の学生チームが制作したオープンソースゲーム「Homehearth」（MITライセンス）のフォークです。エンジン・ゲーム・サーバー・アセットは原作チームによるもので、**私（THUTA ZAW）の変更は `thuta/improvements` ブランチの以下のコミットです。**

## My changes / 私の変更

| Commit | Change | 内容 |
|---|---|---|
| `0ded3122` | **Client-side snapshot interpolation + lag simulator.** The server stamps each UDP snapshot with its simulation time; the client buffers 8 samples per entity and draws remote entities 100 ms in the past, blending position (Lerp) and rotation (Slerp). Handles out-of-order packets and delta-snapshot gaps. Includes a lag simulator (delay, jitter, loss) and a unit check. | スナップショット補間とラグシミュレーター |
| `794c9554` | **Render worker thread fix.** Workers waited on one `condition_variable` with different mutexes (undefined behaviour) and the job queue was changed without a lock (lost wakeups). Now one shared mutex; jobs still run in parallel. | 描画ワーカースレッドの同期修正 |
| `9c84da70` | **Double-click launch fix.** The exe crashed (`0xC0000005`) unless started from Visual Studio, because assets are loaded relative to the working directory. Startup now finds the `Assets` folder. | exeを直接起動した際のクラッシュ修正 |
| `5cf84540` | **In-game Settings.** The pause menu's Settings button only closed the menu; it now opens Options and returns to the running match. | ゲーム中の設定画面を実装 |
| `38b82123` | **Network debug status** in the window title (F9/F10 state, interpolated entity count). | F9/F10の状態をタイトルバーに表示 |
| `4b32b589` | **SoundHandler null check:** sounds start paused and are configured only if loading succeeded. | サウンド読み込み失敗時のnullチェック |
| `7a04658a` | **Build:** Visual Studio 2022 (v143) toolset, runtime DLLs copied next to the exes. | VS2022対応・DLLの自動コピー |

Developed with AI pair-programming assistance (Claude). / 生成AI（Claude）の支援を受けて開発しました。

## Build and run (this fork)

1. Run `build_project.bat` (Premake generates `Workspace.sln` targeting Visual Studio 2022).
2. Open `Workspace.sln`, choose **Release | x64**, build.
3. Start the server (`NetServer\build\bin\...\Homehearth.exe`), then one or more game clients (`Game\build\bin\...\Homehearth.exe`). Both can be double-clicked.
4. Connect to `127.0.0.1`, port `4950`.

**Testing interpolation:** in a match, press **F10** to simulate a bad network (150 ms delay, 50 ms jitter, 5% loss), then **F9** to turn interpolation off/on while watching enemies or another player. The window title shows the current state. The math is unit-tested in `Game/tests/SnapshotInterpolationTest.cpp`.

---

*Original README:*

## Table of contents
* [General info](#general-info)
* [Technologies](#technologies)
* [Setup](#setup)

## General info
This project has been developed using Visual Studio 2019.
It is mainly written in C++ and currently uses the DirectX 11 API for rendering. Whilst still in the early stages, it will one day change the way we look at game engine architecture and expand across all platorms known to mankind. It will feature an absolute non-latency, lagfree multiplayer networking system built from scratch using a completely new relationary multi-threaded system. Feel free to browse the Git repository and try this out for yourself.
	
## Technologies
This project is created with:
* Visual Studio 2019
* DirectX: 11.0
* Premake5
	
## Setup
To run this project, clone and install it locally using:

```
$ git clone https://github.com/Swizzman/DV1573_Stort_Spel
```
The solution `(Workspace.sln)` can easily be built using `build_project.bat` and removed using `clean_project.bat`.
