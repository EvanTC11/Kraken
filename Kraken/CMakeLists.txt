cmake_minimum_required(VERSION 3.28)

project(Kraken)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(Stb REQUIRED)

set(SRC_DIR "src")
file(GLOB SRCS
    "${SRC_DIR}/*.cpp"
    "${SRC_DIR}/*.h"
)

message(STATUS "SRCS: ${SRCS}")

add_library(Kraken STATIC ${SRCS})

target_include_directories(Kraken PRIVATE ${Stb_INCLUDE_DIR})
target_link_libraries(Kraken GLEW::GLEW glfw OpenGL::GL glm::glm assimp::assimp)

if(WIN32)
    target_compile_definitions(Kraken PRIVATE WIN32_LEAN_AND_MEAN)
endif()

set_target_properties(Kraken PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)