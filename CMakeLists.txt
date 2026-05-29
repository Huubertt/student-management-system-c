cmake_minimum_required(VERSION 4.0)
project(Syztem_zarzadzania_studentami C)

set(CMAKE_C_STANDARD 11)

add_executable(Syztem_zarzadzania_studentami main.c
        student.h student.c
)
