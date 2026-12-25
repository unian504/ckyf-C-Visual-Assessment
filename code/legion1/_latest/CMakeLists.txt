# ============================================================
#  深渊军团 · 构建
#
#  工程结构（只读部分已给好）：
#      CMakeLists.txt             ← 你要写
#      include/unit.h             只读
#      include/report.h           只读
#      include/battle.h           只读
#      src/main.cpp               只读
#      include/robot.h            ← 你要写
#      src/robot.cpp              ← 你要写
#      include/enemy.h            ← 你要写
#      src/enemy.cpp              ← 你要写
#      include/army_manager.h     ← 你要写
#      src/army_manager.cpp       ← 你要写
#      src/battle.cpp             ← 你要写
#      src/stages.cpp             ← 你要写
#
#  要求：
#    · C++17
#    · 除 main.cpp 外的所有 .cpp 编成静态库 legion_core
#    · 可执行文件名 legion
#    · 头文件目录 include/
# ============================================================

cmake_minimum_required(VERSION 3.20)
project(AbyssLegion LANGUAGES CXX)

# >>> 在这里写 CMake 配置 <<<
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED On)
add_library(legion_core STATIC ./src/army_manager.cpp ./src/battle.cpp ./src/enemy.cpp ./src/robot.cpp ./src/stages.cpp)
target_include_directories(legion_core PUBLIC include)
add_executable(legion ./src/main.cpp)
target_link_libraries(legion PRIVATE legion_core)

if(TARGET legion)
  set_target_properties(legion PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
  )
endif()
