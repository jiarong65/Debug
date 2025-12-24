cmake_minimum_required(VERSION 3.5)

project(gladTest LANGUAGES CXX C) # 注意：增加 C 语言支持，因为 glad.c 是 C 文件

if(MSVC)
    # 解决中文乱码导致的语法错误 (C4819 / C2001)
    add_compile_options("/utf-8")
    # 解决 APIENTRY 重定义警告 (C4005)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
endif()

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. 定义 GLAD 的路径
set(GLAD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/vendor/Glad)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

# 2. 收集所有源文件（包括 glad.c）
set(PROJECT_SOURCES
    main.cpp
    glwidget.cpp
    glwidget.h
    ${GLAD_DIR}/src/glad.c  # 添加 glad 源文件
)

if(ANDROID)
  add_library(gladTest SHARED ${PROJECT_SOURCES})
else()
  add_executable(gladTest ${PROJECT_SOURCES})
endif()

# 3. 添加包含路径，确保能找到 glad/glad.h
target_include_directories(gladTest PRIVATE
    ${GLAD_DIR}/include
)

# 4. 链接库
target_link_libraries(gladTest PRIVATE Qt5::Widgets)

# 如果你在 Linux 环境下（比如你之前提到的 WSL），可能需要链接 dl 库
if(UNIX AND NOT APPLE AND NOT ANDROID)
    target_link_libraries(gladTest PRIVATE ${CMAKE_DL_LIBS})
endif()
