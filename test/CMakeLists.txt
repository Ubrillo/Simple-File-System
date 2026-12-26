cmake_minimum_required(VERSION 3.14)
project(my_project)

# GoogleTest requires at least c++17
#set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable( fileManagerTest )

target_sources( fileManagerTest PRIVATE
        fileManagerTest.cpp
        ../src/file_manager.cpp
        ../src/folder.cpp
)

target_link_libraries(
        fileManagerTest
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(fileManagerTest)