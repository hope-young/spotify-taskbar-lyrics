# C++ 源码目录 CMakeLists.txt

# 源文件分组
source_group("Source Files" REGULAR_EXPRESSION ".*\\.cpp$")
source_group("Header Files" REGULAR_EXPRESSION ".*\\.h$")

# 查找所有源文件
file(GLOB_RECURSE CPP_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

file(GLOB_RECURSE HEADER_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp"
)

# 添加编译选项
add_compile_options(
    /EHsc  # 异常处理
    /MP    # 多处理器编译
)

# 创建动态链接库
add_library(SpotifyTaskbarLyrics SHARED
    ${CPP_SOURCES}
    ${HEADER_FILES}
)

# 链接库
target_link_libraries(SpotifyTaskbarLyrics
    WindowsCore.lib
    D3D11.lib
    D2D1.lib
    Gdi32.lib
    User32.lib
)

# 导出的符号（供 Go 后端调用）
target_compile_definitions(SpotifyTaskbarLyrics
    PRIVATE
    SPOTIFY_TASKBAR_LYRICS_EXPORTS
)

# PDB 生成
set_target_properties(SpotifyTaskbarLyrics PROPERTIES
    COMPILE_PDB_NAME "SpotifyTaskbarLyrics"
    COMPILE_PDB_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    PDB_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/Release
)
