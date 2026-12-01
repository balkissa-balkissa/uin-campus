cmake_minimum_required(VERSION 3.20)
project(uin-campus VERSION 0.7.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(uincampus
  src/calculs.cpp
  src/carte_campus.cpp
  src/etudiant.cpp
  src/note.cpp
  src/regles.cpp
  src/saisie.cpp
  src/ue.cpp
  src/version.cpp
)

target_include_directories(uincampus PUBLIC include)

target_compile_options(uincampus PRIVATE -Wall -Wextra -Wpedantic)

add_executable(uin-campus app/main.cpp)
target_link_libraries(uin-campus PRIVATE uincampus)

add_executable(carnet app/carnet.cpp)
target_link_libraries(carnet PRIVATE uincampus)

add_executable(tableau app/tableau.cpp)
target_link_libraries(tableau PRIVATE uincampus)

add_executable(carte app/carte.cpp)
target_link_libraries(carte PRIVATE uincampus)
