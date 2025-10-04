cmake_minimum_required(VERSION 3.28)
project(PacMan)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 2.5 COMPONENTS graphics audio REQUIRED)

set(EXECUTABLE_OUTPUT_PATH "${PROJECT_SOURCE_DIR}/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib")

add_subdirectory(src)

target_link_libraries(PacMan sfml-graphics sfml-audio)
target_include_directories(PacMan PRIVATE "${CMAKE_SOURCE_DIR}/src")
target_include_directories(PacMan PRIVATE "${CMAKE_SOURCE_DIR}/src/assets")