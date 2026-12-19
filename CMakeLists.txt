cmake_minimum_required(VERSION 3.28)

project(filesystem)

set(CMAKE_CXX_STANDARD 11)

# The program is the interactive shell; its main() lives in shell.cpp.
# Only ONE .cpp in a target may define main(), so main.cpp (the old
# scratch test) is not listed here.

add_subdirectory(src)

#add_subdirectory(include)

target_compile_options(filesystem PRIVATE 
    -Wall -Wextra -Wpedantic
    -fsanitize=address
    -fno-omit-frame-pointer
    -g
)

target_link_options(filesystem PRIVATE
    -fsanitize=address
)
