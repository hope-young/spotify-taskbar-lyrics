// Spotify Taskbar Lyrics - DLL Main Entry
// 定义 DLL 导出符号

#ifndef SPOTIFY_TASKBAR_LYRICS_DLL_H
#define SPOTIFY_TASKBAR_LYRICS_DLL_H

#ifdef SPOTIFY_TASKBAR_LYRICS_EXPORTS
    #define SPOTIFY_TASKBAR_LYRICS_API __declspec(dllexport)
#else
    #define SPOTIFY_TASKBAR_LYRICS_API __declspec(dllimport)
#endif

// 版本信息
#define SPOTIFY_TASKBAR_LYRICS_VERSION_MAJOR 0
#define SPOTIFY_TASKBAR_LYRICS_VERSION_MINOR 1
#define SPOTIFY_TASKBAR_LYRICS_VERSION_PATCH 0

// 插件接口版本
#define PLUGIN_INTERFACE_VERSION "1.0.0"

#include <string>
#include <memory>

namespace SpotifyTaskbarLyrics {

// 插件状态
enum class PluginState {
    Uninitialized,  // 未初始化
    Initializing,    // 初始化中
    Ready,           // 就绪
    Running,          // 运行中
    Paused,          // 暂停
    Error,           // 错误
    Stopped          // 停止
};

// 歌词数据结构
struct LyricLine {
    int64_t timestamp;      // 时间戳（毫秒）
    std::wstring text;        // 歌词文本
    std::wstring translation; // 翻译文本（可选）
    int64_t duration;        // 持续时间（毫秒）
    
    LyricLine() : timestamp(0), duration(0) {}
    LyricLine(int64_t ts, const std::wstring& t) 
        : timestamp(ts), text(t), duration(0) {}
    LyricLine(int64_t ts, const std::wstring& t, const std::wstring& trans) 
        : timestamp(ts), text(t), translation(trans), duration(0) {}
};

// 歌曲信息
struct SongInfo {
    std::wstring id;           // Spotify 歌曲 ID
    std::wstring title;        // 歌曲标题
    std::wstring artist;       // 艺术家
    std::wstring album;        // 专辑名
    std::wstring albumArtUrl;  // 专辑封面 URL
    int64_t duration;          // 歌曲时长（毫秒）
    int64_t progress;           // 当前播放进度（毫秒）
    bool isPlaying;            // 是否正在播放
    
    SongInfo() : duration(0), progress(0), isPlaying(false) {}
};

// 主题配置
struct ThemeConfig {
    bool followSystem;       // 跟随系统主题
    int textColor;            // 主歌词颜色 (0xAARRGGBB)
    int subTextColor;         // 副歌词颜色
    std::wstring fontFamily; // 字体
    int fontSize;            // 字体大小
    int fontWeight;           // 字重
    
    ThemeConfig() 
        : followSystem(true)
        , textColor(0xFFFFFFFF)
        , subTextColor(0xFF999999)
        , fontFamily(L"Microsoft YaHei UI")
        , fontSize(20)
        , fontWeight(400) {}
};

// 窗口配置
struct WindowConfig {
    int alignment;      // 对齐方式: 0=自动, 1=左, 2=中, 3=右
    int marginLeft;     // 左边距
    int marginRight;    // 右边距
    int lineSpacing;    // 行间距
    
    WindowConfig() 
        : alignment(0)
        , marginLeft(10)
        , marginRight(10)
        , lineSpacing(4) {}
};

// 插件配置
struct PluginConfig {
    bool enable;                   // 是否启用
    ThemeConfig theme;              // 主题配置
    WindowConfig window;            // 窗口配置
    std::wstring configPath;       // 配置文件路径
    
    PluginConfig() : enable(true) {}
};

// 插件接口 - 由 DLL 实现，供 Go 后端调用
class IPluginCallback {
public:
    virtual ~IPluginCallback() = default;
    
    // 歌词更新回调
    virtual void OnLyricsUpdate(const std::wstring& lyricsJson) = 0;
    
    // 歌曲切换回调
    virtual void OnSongChange(const SongInfo& song) = 0;
    
    // 播放状态变化回调
    virtual void OnPlaybackStateChange(bool isPlaying) = 0;
    
    // 错误回调
    virtual void OnError(int errorCode, const std::wstring& errorMessage) = 0;
};

// 插件主接口
class ISpotifyTaskbarLyrics {
public:
    virtual ~ISpotifyTaskbarLyrics() = default;
    
    // 初始化插件
    // 返回: true=成功, false=失败
    virtual bool Initialize(const PluginConfig& config, IPluginCallback* callback) = 0;
    
    // 启动插件
    virtual bool Start() = 0;
    
    // 停止插件
    virtual bool Stop() = 0;
    
    // 销毁插件
    virtual void Destroy() = 0;
    
    // 更新配置
    virtual bool UpdateConfig(const PluginConfig& config) = 0;
    
    // 更新歌词（由 Go 后端调用）
    virtual void UpdateLyrics(const std::wstring& lyricsJson) = 0;
    
    // 更新歌曲信息（由 Go 后端调用）
    virtual void UpdateSongInfo(const SongInfo& song) = 0;
    
    // 更新播放进度（由 Go 后端调用）
    virtual void UpdateProgress(int64_t progressMs) = 0;
    
    // 设置显示/隐藏
    virtual void SetVisible(bool visible) = 0;
    
    // 获取当前状态
    virtual PluginState GetState() const = 0;
    
    // 获取版本
    virtual std::wstring GetVersion() const = 0;
};

// 导出函数 - DLL 入口点
extern "C" {
    // 创建插件实例
    SPOTIFY_TASKBAR_LYRICS_API ISpotifyTaskbarLyrics* CreatePlugin();
    
    // 销毁插件实例
    SPOTIFY_TASKBAR_LYRICS_API void DestroyPlugin(ISpotifyTaskbarLyrics* plugin);
    
    // 获取插件接口版本
    SPOTIFY_TASKBAR_LYRICS_API const char* GetInterfaceVersion();
}

// 工厂函数（供外部调用）
SPOTIFY_TASKBAR_LYRICS_API ISpotifyTaskbarLyrics* CreatePlugin();
SPOTIFY_TASKBAR_LYRICS_API void DestroyPlugin(ISpotifyTaskbarLyrics* plugin);

} // namespace SpotifyTaskbarLyrics

#endif // SPOTIFY_TASKBAR_LYRICS_DLL_H
