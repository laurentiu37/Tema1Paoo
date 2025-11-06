cmake_minimum_required(VERSION 3.16)
project(GalleryApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# headers in include/ si sources in src/
include_directories(${PROJECT_SOURCE_DIR}/include)

add_executable(galeriefoto
    src/main.cpp
    src/Photo.cpp
)

if(MSVC)
    target_compile_definitions(galeriefoto PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

# == Build executabil in root ==
set_target_properties(galeriefoto PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}
) 