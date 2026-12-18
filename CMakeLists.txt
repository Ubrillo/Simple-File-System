cmake_minimum_required(VERSION 3.28)

project(FileManager)

set(CMAKE_CXX_STANDARD 11)

# The program is the interactive shell; its main() lives in shell.cpp.
# Only ONE .cpp in a target may define main(), so main.cpp (the old
# scratch test) is not listed here.

add_subdirectory(source)

add_subdirectory(filemanager)
