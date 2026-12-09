cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(music_catalog VERSION 0.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(USE_GTEST "Build gtest tests" ON)

add_subdirectory(MusicCatalog)

add_executable(musiccatalog main.cpp)
target_link_libraries(musiccatalog PRIVATE musiccatalogl)

if(USE_GTEST)
    find_package(GTest QUIET)

    if(GTest_FOUND)
        enable_testing()
        add_subdirectory(tests)
    else()
        message(STATUS "GTest not found, tests will not be built")
    endif()
endif()
