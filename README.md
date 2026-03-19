# 🎵 Spotify Taskbar Lyrics

> 在 Windows 任务栏上显示 Spotify 实时歌词

[![License](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%2010%2F11-green.svg)]()
[![C++](https://img.shields.io/badge/C++-20-blue.svg)]()
[![Go](https://img.shields.io/badge/Go-1.21+-blue.svg)]()

---

## 📖 项目概述

本项目旨在为 Spotify 提供 Windows 任务栏歌词显示功能，类似于 macOS 的 MenuBar 歌词和 go-musicfox 的任务栏歌词实现。

### ✨ 功能特性

- 🎵 在 Windows 任务栏显示实时歌词
- 🎨 支持主歌词 + 翻译歌词双行显示
- 🌓 自动跟随 Windows 深色/浅色主题
- 📍 智能检测任务栏图标位置（居中/居左）
- ⌨️ 快捷键调整歌词字体大小
- ⚙️ 完整的配置文件支持（TOML/INI）
- 🔄 实时监听 Spotify 播放状态变化
- 📊 低资源占用（CPU < 5%, 内存 < 50MB）

---

## 🏗️ 技术架构

```
┌─────────────────────────────────────────────────────────────┐
│                   Spotify Taskbar Lyrics                      │
├───────────────────┬────────────────────┬────────────────────┤
│   C++20 DLL       │      Go Backend    │  Lyricify Lib     │
│  (Direct2D 渲染)  │  (Spotify API +    │ (歌词解析/搜索)   │
│                   │   状态监听)        │                    │
└───────────────────┴────────────────────┴────────────────────┘
         ↑                    ↑                    ↑
    任务栏窗口           HTTP/gRPC             C# 歌词处理
   硬件加速渲染       IPC 通信              QQ音乐/网易云
```

### 核心模块

| 模块 | 技术选型 | 说明 |
|-----|---------|------|
| 任务栏渲染 | C++20 + Direct2D | 硬件加速，低 CPU 占用 |
| Spotify 连接 | Go + Spotify Web API | 获取播放状态、进度 |
| 歌词获取 | Lyricify-Lyrics-Helper | QQ音乐/网易云歌词搜索 |
| 状态同步 | IPC (HTTP/gRPC) | DLL 与 Go 后端通信 |

---

## 🚀 快速开始

### 环境要求

- Windows 10/11 (x64)
- Go 1.21+
- CMake 3.20+
- Visual Studio 2022 (C++ 编译)
- MinGW-w64 (可选，用于跨平台编译)

### 编译步骤

#### 1. 克隆项目

```bash
git clone https://github.com/hope-young/spotify-taskbar-lyrics.git
cd spotify-taskbar-lyrics
```

#### 2. 初始化子模块

```bash
git submodule update --init --recursive
```

#### 3. 编译 C++ DLL

```bash
cd src/cpp
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

编译完成后，DLL 位于 `build/Release/native.dll`

#### 4. 编译 Go 后端（可选，如需本地开发）

```bash
cd src/go
go build -o spotify-taskbar-lyrics.exe ./cmd
```

#### 5. 部署

将 `native.dll` 和 `spotify-taskbar-lyrics.exe` 放在同一目录，配置好 `config.toml` 后运行即可。

---

## 📁 项目结构

```
spotify-taskbar-lyrics/
├── src/
│   ├── cpp/                    # C++ DLL 源代码
│   │   ├── src/
│   │   │   ├── dllmain/       # DLL 入口
│   │   │   ├── window/        # 窗口管理
│   │   │   ├── renderer/      # Direct2D 渲染
│   │   │   ├── config/        # 配置管理
│   │   │   └── theme/         # 主题检测
│   │   ├── include/           # 头文件
│   │   └── CMakeLists.txt
│   └── go/                    # Go 后端源代码
│       ├── cmd/               # 程序入口
│       ├── internal/           # 内部包
│       └── go.mod
├── libs/
│   ├── Lyricify-Lyrics-Helper/ # 歌词解析库（子模块）
│   └── Taskbar-Lyrics/        # 参考项目（子模块）
├── docs/                       # 项目文档
│   ├── PLAN.md                # 详细开发计划
│   ├── ARCHITECTURE.md         # 架构设计
│   ├── API.md                 # 接口设计
│   └── CHANGELOG.md           # 更新日志
├── scripts/                   # 构建脚本
├── tests/                     # 测试文件
├── config/                    # 配置文件模板
├── .github/
│   └── workflows/            # GitHub Actions
├── README.md
├── LICENSE
└── CONTRIBUTING.md
```

---

## 🔧 开发指南

详见 [CONTRIBUTING.md](CONTRIBUTING.md)

### 开发环境搭建

1. 安装 Visual Studio 2022 (C++ 桌面开发)
2. 安装 Go 1.21+
3. 安装 CMake 3.20+
4. 克隆项目并初始化子模块

```bash
git clone https://github.com/hope-young/spotify-taskbar-lyrics.git
cd spotify-taskbar-lyrics
git submodule update --init --recursive
```

### 代码规范

- C++: 遵循 C++ Core Guidelines，使用 C++20 模块化架构
- Go: 遵循 Go 代码规范，使用 `gofmt` 格式化
- 提交信息: 遵循 Conventional Commits

---

## 📚 开发文档

| 文档 | 说明 |
|-----|------|
| [PLAN.md](docs/PLAN.md) | 详细开发计划，包含阶段规划 |
| [ARCHITECTURE.md](docs/ARCHITECTURE.md) | 系统架构设计 |
| [API.md](docs/API.md) | 模块间接口设计 |
| [CONTRIBUTING.md](CONTRIBUTING.md) | 贡献指南 |

---

## 🤝 参考项目

本项目参考了以下开源项目：

- [go-musicfox-taskbar-lyrics](https://github.com/DBeidachazi/go-musicfox-taskbar-lyrics) - 任务栏歌词核心实现
- [Lyricify-Lyrics-Helper](https://github.com/WXRIW/Lyricify-Lyrics-Helper) - 歌词解析库
- [Taskbar-Lyrics](https://github.com/mo-jinran/Taskbar-Lyrics) - BetterNCM 插件
- [lyric-for-musicfox](https://github.com/SmileYik/lyric-for-musicfox) - 桌面歌词实现参考

---

## 📄 许可证

本项目基于 Apache License 2.0 许可证开源。

详见 [LICENSE](LICENSE) 文件。

---

## 🙏 致谢

感谢所有开源贡献者的付出！

---

*Enjoy your music with taskbar lyrics! 🎵*
