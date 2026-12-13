cmake_minimum_required(VERSION 3.20)

project(TextSearch VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Text-search engine (Task 1b), built as a library so the gRPC server
# (Task 2) and the test driver (Task 1c) can reuse it.
add_library(textsearch
    src/Analyzer.cpp
    src/Config.cpp
    src/Document.cpp
    src/DocumentStore.cpp
    src/InvertedIndex.cpp
    src/PostingsList.cpp
    src/Printing.cpp
    src/Scorer.cpp
    src/Stemmer.cpp
    src/TextSearchService.cpp
    src/TextUtils.cpp
    src/TokenFilter.cpp
)
target_include_directories(textsearch PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(textsearch PUBLIC cxx_std_20)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(textsearch PRIVATE -Wall -Wextra -Wpedantic)
endif()
