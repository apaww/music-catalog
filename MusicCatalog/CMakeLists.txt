cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(musiccatalog VERSION 0.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(musiccatalogl STATIC CatalogItem.hpp Track.hpp Album.hpp MusicCatalog.hpp MusicCatalog.cpp CatalogStorage.hpp ItemFactory.hpp ItemFactory.cpp FileCatalogStorage.hpp FileCatalogStorage.cpp ConsoleView.hpp ConsoleView.cpp)

target_include_directories(musiccatalogl PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
