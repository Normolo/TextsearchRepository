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

# Use-case test driver (Task 1c).
add_executable(textsearch_driver
    driver/main.cpp
    driver/Reporter.cpp
    driver/UseCases.cpp
)
target_link_libraries(textsearch_driver PRIVATE textsearch)
target_compile_definitions(textsearch_driver PRIVATE
    TEXTSEARCH_RESOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resources"
    TEXTSEARCH_DEFAULT_WORK_DIR="${CMAKE_CURRENT_BINARY_DIR}/driver-work"
)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(textsearch_driver PRIVATE -Wall -Wextra -Wpedantic)
endif()

# gRPC server (Task 2). Skipped, with a message, when gRPC is not installed,
# so the library and the Task 1 driver still build on their own.
find_package(Protobuf QUIET)
find_package(gRPC CONFIG QUIET)

if(Protobuf_FOUND AND gRPC_FOUND)
    find_program(GRPC_CPP_PLUGIN grpc_cpp_plugin REQUIRED)

    # The generated sources are written into the source tree (cpp/generated)
    # so they are kept in the repository; they are regenerated whenever
    # textsearch.proto changes.
    set(PROTO_FILE ${CMAKE_CURRENT_SOURCE_DIR}/proto/textsearch.proto)
    set(GENERATED_DIR ${CMAKE_CURRENT_SOURCE_DIR}/generated)
    set(GENERATED_SOURCES
        ${GENERATED_DIR}/textsearch.pb.cc
        ${GENERATED_DIR}/textsearch.pb.h
        ${GENERATED_DIR}/textsearch.grpc.pb.cc
        ${GENERATED_DIR}/textsearch.grpc.pb.h
    )
    add_custom_command(
        OUTPUT ${GENERATED_SOURCES}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${GENERATED_DIR}
        COMMAND protobuf::protoc
            --proto_path=${CMAKE_CURRENT_SOURCE_DIR}/proto
            --cpp_out=${GENERATED_DIR}
            --grpc_out=${GENERATED_DIR}
            --plugin=protoc-gen-grpc=${GRPC_CPP_PLUGIN}
            ${PROTO_FILE}
        DEPENDS ${PROTO_FILE}
        COMMENT "Generating protobuf and gRPC sources from textsearch.proto"
        VERBATIM
    )

    # Generated code only; built without the project's warning flags.
    add_library(textsearch_proto ${GENERATED_SOURCES})
    target_include_directories(textsearch_proto PUBLIC ${GENERATED_DIR})
    target_link_libraries(textsearch_proto PUBLIC protobuf::libprotobuf gRPC::grpc++)

    add_executable(textsearch_server
        server/main.cpp
        server/MessageConversion.cpp
        server/StatusMapping.cpp
        server/TextSearchServiceImpl.cpp
    )
    target_link_libraries(textsearch_server PRIVATE
        textsearch           # the Task 1 library, reused unchanged
        textsearch_proto
        gRPC::grpc++_reflection
    )
    target_compile_definitions(textsearch_server PRIVATE
        TEXTSEARCH_DEFAULT_CONFIG="${CMAKE_CURRENT_SOURCE_DIR}/config/textsearch.conf"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(textsearch_server PRIVATE -Wall -Wextra -Wpedantic)
    endif()
else()
    message(STATUS "gRPC or Protobuf not found: textsearch_server (Task 2) will not be built")
endif()
