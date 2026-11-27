cmake_minimum_required(VERSION 3.16)
project(sem9 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# По умолчанию собираем Release с оптимизацией -O2.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(CMAKE_CXX_FLAGS_RELEASE "-O2")

# Предупреждения считаются ошибками: код должен собираться чисто.
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Библиотека со всей логикой: структуры данных, ввод, задания.
add_library(sem9_lib STATIC
    src/status.cpp
    src/array_stack.cpp
    src/two_stacks.cpp
    src/ring_buffer.cpp
    src/ring_queue.cpp
    src/array_deque.cpp
    src/view.cpp
    src/input.cpp
    src/cli.cpp
    src/tasks.cpp
)
target_include_directories(sem9_lib PUBLIC include)

# Основная программа: ./build/sem9
add_executable(sem9 src/main.cpp)
target_link_libraries(sem9 PRIVATE sem9_lib)

# Проверочные сценарии: ./build/manual_tests
add_executable(manual_tests tests/manual_tests.cpp)
target_link_libraries(manual_tests PRIVATE sem9_lib)

enable_testing()
add_test(NAME manual_tests COMMAND manual_tests)
