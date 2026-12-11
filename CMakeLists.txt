cmake_minimum_required(VERSION 3.16)
project(EigenProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Eigen3 REQUIRED NO_MODULE)

include(FetchContent)
FetchContent_Declare(
    tinyxml2
    GIT_REPOSITORY https://github.com/leethomason/tinyxml2.git
    GIT_TAG 10.0.0
)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
)
FetchContent_MakeAvailable(tinyxml2 googletest)

add_library(eigenproj
    src/MatrixReaders.cpp
    src/Sources.cpp
    src/EigenSolver.cpp
    src/PowerMethods.cpp
    src/QRMethods.cpp
    src/ResultWriters.cpp
    src/Options.cpp
    src/Factories.cpp
)
target_include_directories(eigenproj PUBLIC src)
target_link_libraries(eigenproj PUBLIC Eigen3::Eigen tinyxml2)

add_executable(eigen src/main.cpp)
target_link_libraries(eigen PRIVATE eigenproj)

enable_testing()
add_executable(eigen_tests tests/test_input.cpp tests/test_solvers.cpp tests/test_output.cpp tests/test_factories.cpp)
target_link_libraries(eigen_tests PRIVATE eigenproj GTest::gtest_main)
add_test(NAME eigen_tests COMMAND eigen_tests)