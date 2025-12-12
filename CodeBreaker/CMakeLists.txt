cmake_minimum_required(VERSION 4.0)
project(CodeBreaker C)

set(CMAKE_C_STANDARD 11)

add_executable(CodeBreaker main.c
        DiffChk.h
        CodeGen.h)

target_link_libraries(CodeBreaker PRIVATE m)