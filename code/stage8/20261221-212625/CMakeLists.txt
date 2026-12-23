# ============================================================
#  女巫的训练 · CMake 配置（你需要补全 4 行）
#
#  工程结构：
#      CMakeLists.txt            ← 你要补全
#      src/main.cpp              入口（只读）
#      src/trainer.cpp           ← 你写的训练场实现
#      include/common.h          Unit 基类（只读）
#      include/trainer.h         训练场接口（只读）
#
#  和每次只写一个 .cpp 不同，这次有 2 个源文件要一起编译：
#      src/main.cpp  +  src/trainer.cpp
#  所以要先把它们编成库，再让可执行文件链接这个库。
# ============================================================

cmake_minimum_required(VERSION 3.20)
project(WitchTraining LANGUAGES CXX)

# >>> TODO 7 <<<
#  设置 C++ 标准为 17，并要求编译器必须支持。
#  提示（两行都要写）：
#      set(CMAKE_CXX_STANDARD 17)
#      set(CMAKE_CXX_STANDARD_REQUIRED ON)

# >>> TODO 7 在这里写 <<<
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# >>> TODO 8 <<<
#  三件事，缺一不可：
#
#    (1) 把 src/trainer.cpp 编成静态库 witch_core：
#            add_library(witch_core STATIC src/trainer.cpp)
#
#    (2) 把 src/main.cpp 编成可执行文件 witch_train：
#            add_executable(witch_train src/main.cpp)
#
#    (3) 让 witch_train 能找到头文件、并链接 witch_core：
#            target_include_directories(witch_core PUBLIC include)
#            target_link_libraries(witch_train PRIVATE witch_core)
#
#  常见报错对照：
#      漏了 (1)  → undefined reference to `witch::TrainingGround1()'
#      漏了 (3) 前半 → trainer.h: No such file or directory
#      漏了 (3) 后半 → undefined reference to `witch::TrainingGround1()'

# >>> TODO 8 在这里写 <<<
add_library(witch_core STATIC src/trainer.cpp)
add_executable(witch_train src/trainer.cpp)
target_include_directories(witch_core PUBLIC include)
target_link_libraries(witch_train PRIVATE witch_core)




# 下面是构建产物落地的位置，不用改
if(TARGET witch_train)
  set_target_properties(witch_train PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
  )
endif()
