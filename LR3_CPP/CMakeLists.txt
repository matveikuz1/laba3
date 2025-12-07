cmake_minimum_required(VERSION 3.10)
project(untitled)

set(CMAKE_CXX_STANDARD 14)

set(SOURCES
        interface.cpp

        f_list.cpp
        hash-t.cpp
        l_list.cpp
        arr.cpp
        stack.cpp
        tree.cpp
        queue.cpp

)

set(HEADERS
        hash-t.h
        f_list.h
        l_list.h
        hash-t.h
        arr.h
        stack.h
        queue.h
        tree.h



)


add_executable(untitled ${SOURCES} ${HEADERS})


