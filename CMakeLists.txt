cmake_minimum_required(VERSION 3.16)
project(SpaceChallenge)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(space_challenge
        src/main.cpp
        src/rocket.cpp
        src/file_parser.cpp
        src/stages.cpp
)

target_include_directories(space_challenge PRIVATE include)