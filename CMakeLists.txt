cmake_minimum_required(VERSION 3.10)
project(laba_4)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.2
)
FetchContent_MakeAvailable(googletest)

add_executable(laba_4 main.cpp)
target_include_directories(laba_4 PRIVATE include)

add_executable(tests tests/tests.cpp)
target_include_directories(tests PRIVATE include)
target_link_libraries(tests gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)