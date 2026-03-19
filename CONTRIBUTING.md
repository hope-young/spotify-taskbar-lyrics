# 🤝 贡献指南

感谢您对 Spotify Taskbar Lyrics 项目的兴趣！我们欢迎任何形式的贡献，无论是新功能、bug 修复还是文档改进。

---

## 📋 目录

- [行为准则](#行为准则)
- [快速开始](#快速开始)
- [开发环境](#开发环境)
- [开发流程](#开发流程)
- [代码规范](#代码规范)
- [提交规范](#提交规范)
- [分支管理](#分支管理)
- [测试](#测试)
- [文档](#文档)
- [版本发布](#版本发布)

---

## 行为准则

请尊重所有参与项目的成员。所有贡献者都必须遵守我们的行为准则。

---

## 快速开始

### Fork 项目

1. 点击 GitHub 页面右上角的 **Fork** 按钮
2. 克隆您 Fork 的仓库到本地

```bash
git clone https://github.com/YOUR_USERNAME/spotify-taskbar-lyrics.git
cd spotify-taskbar-lyrics
```

### 添加上游仓库

```bash
git remote add upstream https://github.com/hope-young/spotify-taskbar-lyrics.git
```

### 初始化子模块

```bash
git submodule update --init --recursive
```

### 创建功能分支

```bash
git checkout -b feature/your-feature-name
```

---

## 开发环境

### 环境要求

| 工具 | 版本要求 | 说明 |
|-----|---------|------|
| Windows | 10/11 | 开发平台 |
| Visual Studio | 2022+ | C++ 编译 |
| Go | 1.21+ | 后端开发 |
| CMake | 3.20+ | 构建工具 |
| Git | 2.30+ | 版本控制 |

### Windows 开发环境搭建

#### 1. 安装 Visual Studio 2022

下载并安装 [Visual Studio 2022](https://visualstudio.microsoft.com/downloads/)，选择以下工作负载：
- ✅ **使用 C++ 的桌面开发**
- ✅ **.NET 桌面开发**（可选）

#### 2. 安装 Go

下载并安装 [Go 1.21+](https://go.dev/dl/)

#### 3. 安装 CMake

下载并安装 [CMake 3.20+](https://cmake.org/download/)

#### 4. 验证安装

```bash
# 验证各工具版本
cl.exe  # C++ 编译器
go version  # Go 版本
cmake --version  # CMake 版本
git --version  # Git 版本
```

---

## 开发流程

### 1. 选择任务

- 查看 [Issues](https://github.com/hope-young/spotify-taskbar-lyrics/issues)
- 查找 `good first issue` 或 `help wanted` 标签
- 在 Issue 下留言认领

### 2. 创建分支

```bash
# 基于 main 分支创建新分支
git checkout main
git pull upstream main
git checkout -b feature/your-feature-name
```

### 3. 开发

```bash
# 进行开发...
# 编写代码
# 编写测试
# 运行测试确保通过
```

### 4. 提交

```bash
git add .
git commit -m "feat: add new feature"
```

### 5. 同步上游

```bash
# 定期同步上游最新代码
git fetch upstream
git rebase upstream/main
```

### 6. Push 并创建 PR

```bash
git push origin feature/your-feature-name
```

然后在 GitHub 上创建 Pull Request。

### 7. Code Review

- 等待维护者 Review
- 根据反馈进行修改
- 获得 Approval 后合并

---

## 代码规范

### C++ 代码规范

遵循 [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/)，使用 C++20 标准：

```cpp
// ✅ 好的示例
#include <string>
#include <memory>

class LyricsRenderer {
public:
    explicit LyricsRenderer(std::wstring_view text) 
        : text_(text) {}
    
    void Render() const {
        // 渲染逻辑
    }

private:
    std::wstring text_;
};

// ❌ 避免
class BadClass {
    std::string text;  // 不使用 override
public:
    BadClass(std::string t) { text = t; }  // 不使用初始化列表
};
```

### Go 代码规范

遵循 [Go Code Review Comments](https://github.com/golang/go/wiki/CodeReviewComments)：

```go
// ✅ 好的示例
func NewLyricsProvider(client *http.Client) *LyricsProvider {
    return &LyricsProvider{
        client: client,
    }
}

// ❌ 避免
func NewLyricsProvider (client *http.Client) *LyricsProvider {
    p := &LyricsProvider{}
    p.client = client
    return p
}
```

### 格式化

```bash
# C++ 使用 clang-format
clang-format -i src/cpp/**/*.cpp

# Go 使用 gofmt
gofmt -w src/go/
```

---

## 提交规范

遵循 [Conventional Commits](https://www.conventionalcommits.org/)：

```
<type>(<scope>): <subject>

<body>

<footer>
```

### Type 类型

| Type | 说明 |
|------|------|
| feat | 新功能 |
| fix | Bug 修复 |
| docs | 文档更新 |
| style | 代码格式（不影响功能） |
| refactor | 重构 |
| test | 测试相关 |
| chore | 构建/工具相关 |
| perf | 性能优化 |

### 示例

```
feat(lyrics): 添加歌词时间轴同步功能

实现歌词与 Spotify 播放进度的实时同步，
支持动态偏移校准。

Closes #123
```

---

## 分支管理

### 分支命名

```
feature/<issue-number>-<short-description>
bugfix/<issue-number>-<short-description>
docs/<issue-number>-<short-description>
refactor/<issue-number>-<short-description>
```

### 示例

```
feature/42-spotify-oauth
bugfix/56-lyrics-sync-fix
docs/78-update-readme
```

### 保护分支

- `main` 分支受到保护，不能直接 push
- 所有 PR 必须经过 Code Review
- 必须通过 CI 测试

---

## 测试

### C++ 测试

使用 Google Test：

```cpp
#include <gtest/gtest.h>

TEST(LyricsTest, ParseLRC) {
    LyricsParser parser;
    auto lyrics = parser.Parse("[00:00.00]Hello World");
    EXPECT_EQ(lyrics.size(), 1);
}
```

### Go 测试

```go
func TestLyricsSync(t *testing.T) {
    provider := NewLyricsProvider()
    lyrics, err := provider.GetLyrics("song-id")
    if err != nil {
        t.Fatalf("unexpected error: %v", err)
    }
    if len(lyrics.Lines) == 0 {
        t.Error("expected lyrics to have lines")
    }
}
```

### 运行测试

```bash
# C++ 测试
cd src/cpp/build
ctest --output-on-failure

# Go 测试
cd src/go
go test ./...
```

---

## 文档

### 文档位置

- 用户文档：`docs/`
- 代码注释：紧跟代码
- API 文档：`docs/API.md`

### 更新文档

如果您的更改涉及：
- 新功能 → 更新 README.md 和相关文档
- API 变更 → 更新 docs/API.md
- 架构变更 → 更新 docs/ARCHITECTURE.md

---

## 版本发布

### 发布流程

1. 创建 Release 分支
2. 更新版本号
3. 更新 CHANGELOG.md
4. 创建 GitHub Release
5. 编译并上传二进制文件

### 版本号规范

遵循语义化版本 (SemVer)：

```
MAJOR.MINOR.PATCH
```

- MAJOR: 不兼容的 API 变更
- MINOR: 向后兼容的功能新增
- PATCH: 向后兼容的 bug 修复

---

## 🙏 感谢

感谢所有贡献者的付出！

<a href="https://github.com/hope-young/spotify-taskbar-lyrics/graphs/contributors">
  <img src="https://contrib.rocks/image?repo=hope-young/spotify-taskbar-lyrics" />
</a>
