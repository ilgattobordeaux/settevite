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
add_library(mc src/estimator.cpp src/gbm.cpp src/option.cpp src/pi.cpp src/random.cpp src/yield_curve.cpp)
target_include_directories(mc PUBLIC include)
target_compile_options(mc PRIVATE -Wall -Wextra)

# Missão 1.
add_executable(mission01 missions/01_pi/main.cpp)
target_link_libraries(mission01 PRIVATE mc)
target_compile_options(mission01 PRIVATE -Wall -Wextra)

# Missão 2.
add_executable(mission02 missions/02_gbm/main.cpp)
target_link_libraries(mission02 PRIVATE mc)
target_compile_options(mission02 PRIVATE -Wall -Wextra)

# Missão 3.
add_executable(mission03 missions/03_curve/main.cpp)
target_link_libraries(mission03 PRIVATE mc)
target_compile_options(mission03 PRIVATE -Wall -Wextra)

# Missão 4.
add_executable(mission04 missions/04_call/main.cpp)
target_link_libraries(mission04 PRIVATE mc)
target_compile_options(mission04 PRIVATE -Wall -Wextra)

add_executable(mission04_image missions/04_call/image.cpp)
target_link_libraries(mission04_image PRIVATE mc)
target_compile_options(mission04_image PRIVATE -Wall -Wextra)

# Testes. O Catch2 é descarregado na primeira configuração (precisa de internet).
include(CTest)
if(BUILD_TESTING)
  include(FetchContent)
  FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.7.1
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(Catch2)

  add_executable(unit_tests
    tests/test_estimator.cpp tests/test_gbm.cpp tests/test_option.cpp tests/test_yield_curve.cpp)
  target_link_libraries(unit_tests PRIVATE mc Catch2::Catch2WithMain)
  add_test(NAME unit_tests COMMAND unit_tests)
  add_test(NAME mission01_verification COMMAND mission01 ${CMAKE_BINARY_DIR}/mission01_test.csv)
  add_test(NAME mission02_verification COMMAND mission02 ${CMAKE_BINARY_DIR}/mission02_test)
  add_test(NAME mission03_verification COMMAND mission03
    ${CMAKE_SOURCE_DIR}/missions/03_curve/data/eiopa_eur_20261130.csv ${CMAKE_BINARY_DIR}/mission03_test)
  add_test(NAME mission04_verification COMMAND mission04 ${CMAKE_BINARY_DIR}/mission04_test)
  add_test(NAME mission04_image COMMAND mission04_image ${CMAKE_BINARY_DIR}/mission04_image_test)
endif()
