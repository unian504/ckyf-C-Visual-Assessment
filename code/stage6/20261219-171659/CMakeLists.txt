
# ============================================================
#  符文枢纽 · 构建
#
#  【本关目标】写一份 CMakeLists.txt，把多文件 C++ 工程建起来。
#
#  ────────────────────────────────────────────────────────────
#  【怎么作答】
#  每个知识点都给了**完整写法**，在它下方留白处照着打一遍。
#  一共 5 个知识点。全部写对，cmake 才能 configure + build 成功。
#  ────────────────────────────────────────────────────────────
#
#  工程结构（已给好，只读）：
#      CMakeLists.txt          ← 你要补全这个文件
#      src/main.cpp            入口
#      src/combat/arena.cpp    战斗逻辑
#      include/arena.h         对外接口
#      include/unit.h          单位类
# ============================================================

cmake_minimum_required(VERSION 3.20)
project(DungeonHub LANGUAGES CXX)

# ============================================================
#  知识点 1：指定 C++ 标准
#
#  语法：
#    · CMAKE_CXX_STANDARD 指定标准版本（14 / 17 / 20）
#    · CMAKE_CXX_STANDARD_REQUIRED ON 表示「编译器不支持就报错」，
#      而不是悄悄降级到旧标准 —— 后者会让代码莫名编不过
#    · CMAKE_CXX_EXTENSIONS OFF 表示不用编译器私有扩展（如 gnu++17），
#      保证代码在 clang / MSVC 上也能编
#
#  写法（照抄一遍）：
#      set(CMAKE_CXX_STANDARD 17)
#      set(CMAKE_CXX_STANDARD_REQUIRED ON)
#      set(CMAKE_CXX_EXTENSIONS OFF)
#
#  >>> 知识点 1：在下面写这三行 <<<
     set(CMAKE_CXX_STANDARD 17)
     set(CMAKE_CXX_STANDARD_REQUIRED ON)
     set(CMAKE_CXX_EXTENSIONS OFF)


# ============================================================
#  知识点 2：静态库
#
#  语法：
#    · add_library(<名字> STATIC <源文件...>)
#    · STATIC 表示静态库（.a / .lib），编译期链接进可执行文件
#      另一种是 SHARED（动态库），运行期才加载
#    · 库名写 arena，产出的文件会自动加前缀后缀：libarena.a
#
#  写法（照抄一遍）：
#      add_library(arena STATIC src/combat/arena.cpp)
#
#  >>> 知识点 2：在下面写这一行 <<<
add_library(arena STATIC src/combat/arena.cpp)


# ============================================================
#  知识点 3：可执行文件
#
#  语法：
#    · add_executable(<名字> <源文件...>)
#    · 一个 CMakeLists 里有几个 add_executable 就产出几个程序
#    · 这里程序名是 dungeon_hub
#
#  写法（照抄一遍）：
#      add_executable(dungeon_hub src/main.cpp)
#
#  >>> 知识点 3：在下面写这一行 <<<
 add_executable(dungeon_hub src/main.cpp)


# ============================================================
#  知识点 4：头文件搜索路径 + 链接
#
#  语法：
#    · target_include_directories(<目标> PUBLIC <目录>)
#        给目标加头文件搜索目录，等价于编译器的 -Iinclude
#        PUBLIC 表示「这个目录我用了，谁链接我谁也能用」
#    · target_link_libraries(<目标> PRIVATE <库名>)
#        让可执行文件链接静态库
#        PRIVATE 表示「只是内部实现细节，不传给下游」
#    · ⚠ 顺序很重要：add_library / add_executable 必须写在
#      target_* 之前，否则 CMake 报
#      "Cannot specify link libraries for target which is not built"
#
#  写法（照抄一遍）：
#      target_include_directories(arena PUBLIC include)
#      target_link_libraries(dungeon_hub PRIVATE arena)
#
#  >>> 知识点 4：在下面写这两行 <<<
      target_include_directories(arena PUBLIC include)
      target_link_libraries(dungeon_hub PRIVATE arena)


# ============================================================
#  知识点 5：设置输出目录
#
#  语法：
#    · set_target_properties(<目标> PROPERTIES <属性> <值>)
#    · RUNTIME_OUTPUT_DIRECTORY 控制可执行文件落到哪
#    · 这里让它直接落在 CMAKE_BINARY_DIR（构建根目录），
#      避免 exe 埋在 build/Debug/ 之类的子目录里
#
#  写法（照抄一遍）：
#      set_target_properties(dungeon_hub PROPERTIES
#        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
#      )
#
#  >>> 知识点 5：在下面写这一段 <<<
set_target_properties(dungeon_hub PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
      )
