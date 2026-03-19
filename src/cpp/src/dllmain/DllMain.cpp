// Spotify Taskbar Lyrics - DLL Main Entry Point
// 任务栏歌词 DLL 入口点

#include <windows.h>
#include <iostream>
#include <memory>
#include <string>

#include "plugin.h"

// 日志宏
#ifdef _DEBUG
    #define LOG(fmt, ...) \
        do { \
            wchar_t __buf[1024]; \
            swprintf_s(__buf, fmt L"\n", ##__VA_ARGS__); \
            OutputDebugStringW(__buf); \
        } while(0)
#else
    #define LOG(fmt, ...) do {} while(0)
#endif

// 插件实现类
class SpotifyTaskbarLyricsPlugin : public SpotifyTaskbarLyrics::ISpotifyTaskbarLyrics {
public:
    SpotifyTaskbarLyricsPlugin() : state_(SpotifyTaskbarLyrics::PluginState::Uninitialized) {}
    virtual ~SpotifyTaskbarLyricsPlugin() = default;

    // ISpotifyTaskbarLyrics 接口实现
    bool Initialize(const SpotifyTaskbarLyrics::PluginConfig& config, 
                   SpotifyTaskbarLyrics::IPluginCallback* callback) override {
        LOG(L"[Plugin] Initializing with config path: %s", config.configPath.c_str());
        config_ = config;
        callback_ = callback;
        state_ = SpotifyTaskbarLyrics::PluginState::Ready;
        return true;
    }

    bool Start() override {
        if (state_ != SpotifyTaskbarLyrics::PluginState::Ready) {
            LOG(L"[Plugin] Cannot start, current state: %d", (int)state_);
            return false;
        }
        LOG(L"[Plugin] Starting...");
        state_ = SpotifyTaskbarLyrics::PluginState::Running;
        return true;
    }

    bool Stop() override {
        LOG(L"[Plugin] Stopping...");
        state_ = SpotifyTaskbarLyrics::PluginState::Stopped;
        return true;
    }

    void Destroy() override {
        LOG(L"[Plugin] Destroying...");
        state_ = SpotifyTaskbarLyrics::PluginState::Uninitialized;
        callback_ = nullptr;
    }

    bool UpdateConfig(const SpotifyTaskbarLyrics::PluginConfig& config) override {
        LOG(L"[Plugin] Updating config");
        config_ = config;
        return true;
    }

    void UpdateLyrics(const std::wstring& lyricsJson) override {
        LOG(L"[Plugin] Updating lyrics: %s", lyricsJson.substr(0, 100).c_str());
    }

    void UpdateSongInfo(const SpotifyTaskbarLyrics::SongInfo& song) override {
        LOG(L"[Plugin] Updating song info: %s - %s", song.title.c_str(), song.artist.c_str());
    }

    void UpdateProgress(int64_t progressMs) override {
        // LOG(L"[Plugin] Progress: %lld ms", progressMs);
    }

    void SetVisible(bool visible) override {
        LOG(L"[Plugin] SetVisible: %s", visible ? L"true" : L"false");
    }

    SpotifyTaskbarLyrics::PluginState GetState() const override {
        return state_;
    }

    std::wstring GetVersion() const override {
        return L"0.1.0";
    }

private:
    SpotifyTaskbarLyrics::PluginConfig config_;
    SpotifyTaskbarLyrics::IPluginCallback* callback_ = nullptr;
    SpotifyTaskbarLyrics::PluginState state_;
};

// DLL 入口点
BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    switch (fdwReason) {
        case DLL_PROCESS_ATTACH:
            DisableThreadLibraryCalls(hinstDLL);
            LOG(L"[DLL] Process attach");
            break;
        case DLL_PROCESS_DETACH:
            LOG(L"[DLL] Process detach");
            break;
        case DLL_THREAD_ATTACH:
            break;
        case DLL_THREAD_DETACH:
            break;
    }
    return TRUE;
}

// 导出函数实现
extern "C" {
    
    SPOTIFY_TASKBAR_LYRICS_API 
    SpotifyTaskbarLyrics::ISpotifyTaskbarLyrics* CreatePlugin() {
        LOG(L"[DLL] CreatePlugin called");
        return new (std::nothrow) SpotifyTaskbarLyricsPlugin();
    }
    
    SPOTIFY_TASKBAR_LYRICS_API 
    void DestroyPlugin(SpotifyTaskbarLyrics::ISpotifyTaskbarLyrics* plugin) {
        LOG(L"[DLL] DestroyPlugin called");
        if (plugin) {
            delete plugin;
        }
    }
    
    SPOTIFY_TASKBAR_LYRICS_API 
    const char* GetInterfaceVersion() {
        return PLUGIN_INTERFACE_VERSION;
    }
}
