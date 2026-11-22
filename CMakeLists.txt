cmake_minimum_required(VERSION 3.20)
project(uin-campus VERSION 0.4.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(uincampus_core
    src/regles.cpp
    src/saisie.cpp
    src/calculs.cpp
)
target_include_directories(uincampus_core PUBLIC include)

add_executable(uin-campus app/main.cpp)
target_link_libraries(uin-campus PRIVATE uincampus_core)

add_executable(carnet app/carnet.cpp)
target_link_libraries(carnet PRIVATE uincampus_core)
