cmake_minimum_required(VERSION 3.14)
project(TimeSeriesAnomaly VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(anomaly_lib
    src/data_loader.cpp
    src/preprocessor.cpp
    src/statistical_detector.cpp
    src/moving_average.cpp
    src/isolation_forest.cpp
    src/evaluator.cpp
)
target_include_directories(anomaly_lib PUBLIC include)

add_executable(anomaly_detector src/main.cpp)
target_link_libraries(anomaly_detector anomaly_lib)

enable_testing()
add_executable(tests tests/test_detector.cpp)
target_link_libraries(tests anomaly_lib)
add_test(NAME AnomalyTests COMMAND tests)
