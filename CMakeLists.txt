cmake_minimum_required(VERSION 3.16)
project(mc_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Sem isto o CMake compila sem otimizações, e a simulação fica muito mais lenta.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

# A biblioteca, partilhada por todas as missões.
add_library(mc src/estimator.cpp src/pi.cpp)
target_include_directories(mc PUBLIC include)
target_compile_options(mc PRIVATE -Wall -Wextra)

# Missão 1.
add_executable(mission01 missions/01_pi/main.cpp)
target_link_libraries(mission01 PRIVATE mc)
target_compile_options(mission01 PRIVATE -Wall -Wextra)

# Testes. O Catch2 é descarregado na primeira configuração (precisa de internet).
include(CTest)
if(BUILD_TESTING)
  include(FetchContent)
  FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.7.1
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(Catch2)

  add_executable(unit_tests tests/test_estimator.cpp)
  target_link_libraries(unit_tests PRIVATE mc Catch2::Catch2WithMain)
  add_test(NAME unit_tests COMMAND unit_tests)
  add_test(NAME mission01_verification COMMAND mission01 ${CMAKE_BINARY_DIR}/mission01_test.csv)
endif()
