cmake_minimum_required(VERSION 3.20)
project(RBaseLib)

add_library(RBaseLib SHARED
        api.hpp
        file.hpp
        file.cpp
        readable.hpp
        readable.cpp
        assert.hpp
        assert.cpp
        logger.hpp
        logger.cpp
        writable.hpp
        writable.cpp
        machine_utils.cpp
        machine_utils.hpp
        math_util.cpp
        math_util.hpp)

set_target_properties(RBaseLib PROPERTIES
        OUTPUT_NAME libbase
        CXX_STANDARD 20
        CXX_STANDARD_REQUIRED TRUE
        CXX_EXTENSIONS FALSE)

target_include_directories(RBaseLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
