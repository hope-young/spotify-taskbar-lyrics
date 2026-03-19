cmake_minimum_required(VERSION 3.20)
project(SpotifyTaskbarLyrics VERSION 0.1.0 LANGUAGES CXX)

# 设置 C++20 标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)

# Windows 特定配置
if(WIN32)
    add_definitions(-DUNICODE -D_UNICODE)
    add_definitions(-DWIN32_LEAN_AND_MEAN)
    add_definitions(-DNOMINMAX)
    
    # 启用 Direct2D
    require_imported_target("WindowsCore.lib" CORELIB)
endif()

# 警告级别
if(MSVC)
    add_compile_options(/W4 /WX-)  # MSVC: W4 警告级别，关闭警告作为错误（开发时可关闭）
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# 目录结构
include_directories(${CMAKE_SOURCE_DIR}/src/cpp/include)
include_directories(${CMAKE_SOURCE_DIR}/libs)

# 源码目录
add_subdirectory(src/cpp/src)

# 子模块检查
find_package(Git QUIET)
if(Git_FOUND)
    message(STATUS "Git found: ${GIT_EXECUTABLE}")
    message(STATUS "Submodules check:")
    execute_process(
        COMMAND ${GIT_EXECUTABLE} submodule status
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE SUBMODULE_STATUS
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    message(STATUS "${SUBMODULE_STATUS}")
endif()

# 安装目标
install(TARGETS SpotifyTaskbarLyrics
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# 卸载目标
add_custom_target(uninstall
    COMMAND ${CMAKE_COMMAND} -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake_uninstall.cmake"
)
