cmake_minimum_required(VERSION 3.20)

project(gp5_to_midi LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    kaitai_struct_cpp_stl_runtime
    GIT_REPOSITORY https://github.com/kaitai-io/kaitai_struct_cpp_stl_runtime.git
    GIT_TAG master
)

FetchContent_GetProperties(kaitai_struct_cpp_stl_runtime)
if(NOT kaitai_struct_cpp_stl_runtime_POPULATED)
    FetchContent_Populate(kaitai_struct_cpp_stl_runtime)
endif()

set(KAITAI_RUNTIME_DIR "${kaitai_struct_cpp_stl_runtime_SOURCE_DIR}")

add_executable(gp5_to_midi
    ${CMAKE_CURRENT_SOURCE_DIR}/gp5_to_midi.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/guitar_pro_5.cpp
    ${KAITAI_RUNTIME_DIR}/kaitai/kaitaistream.cpp
)

target_include_directories(gp5_to_midi
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${KAITAI_RUNTIME_DIR}
)

if(MSVC)
    target_compile_definitions(gp5_to_midi
        PRIVATE
            KS_STR_ENCODING_WIN32API
    )
endif()
