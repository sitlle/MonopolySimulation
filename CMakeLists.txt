cmake_minimum_required(VERSION 3.16)
project(MonopolySimulation LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(monopoly_core
    src/core/board.cpp
    src/core/game_engine.cpp
    src/core/random_source.cpp
    src/events/event_bus.cpp
    src/statistics/lap_statistics.cpp
    src/statistics/lap_csv.cpp
)
target_include_directories(monopoly_core PUBLIC src)

add_executable(monopoly_simulation src/main.cpp)
target_link_libraries(monopoly_simulation PRIVATE monopoly_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(core_tests tests/core_tests.cpp)
    target_link_libraries(core_tests PRIVATE monopoly_core)
    add_test(NAME core_tests COMMAND core_tests)
    add_executable(statistics_tests tests/statistics_tests.cpp)
    target_link_libraries(statistics_tests PRIVATE monopoly_core)
    add_test(NAME statistics_tests COMMAND statistics_tests)
endif()
