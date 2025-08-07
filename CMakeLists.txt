cmake_minimum_required(VERSION 3.31)
project(c99_first_steps C)

set(CMAKE_C_STANDARD 99)

add_executable(c99_first_steps main.c
        boiteaoutils.c
        boiteaoutils.h)
