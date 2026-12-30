cmake_minimum_required(VERSION 3.20)
project(Procedural_Generation CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(MPI REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Threads REQUIRED)

add_executable(Procedural_Generation
        main.cpp
        display.cpp
        generator_threads.cpp
        generator_mpi.cpp)
target_link_libraries(Procedural_Generation PRIVATE
        MPI::MPI_CXX
        OpenGL::GL
        Threads::Threads
        user32
        gdi32)
