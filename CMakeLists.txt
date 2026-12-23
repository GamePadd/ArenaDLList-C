cmake_minimum_required(VERSION 3.20)
set(CMAKE_C_STANDART 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
project(ArenaDLList)

set (SOURCES
	main.c
	arena.c
)

add_executable(ArenaDLList ${SOURCES})