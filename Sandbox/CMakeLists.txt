cmake_minimum_required(VERSION 3.28)
project(Sandbox)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(Kraken_DIR "../Kraken")
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/${Kraken_DIR} ${CMAKE_CURRENT_BINARY_DIR}/Kraken)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(assimp REQUIRED)

set(SRCS src/main.cpp)
add_executable(Sandbox ${SRCS})
target_compile_features(Sandbox PRIVATE cxx_std_23)

target_include_directories(Sandbox PRIVATE ${Kraken_DIR}/src)

target_compile_definitions(Sandbox PRIVATE SANDBOX_SHADER_PATH="${CMAKE_CURRENT_SOURCE_DIR}/res/test.Shader")
target_compile_definitions(Sandbox PRIVATE SANDBOX_SQUARE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/res/square.obj")
target_compile_definitions(Sandbox PRIVATE SANDBOX_CUBE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/res/cube.obj")


if (WIN32)
    target_compile_definitions(Sandbox PRIVATE WIN32_LEAN_AND_MEAN)
endif()

target_link_libraries(Sandbox GLEW::GLEW glfw OpenGL::GL glm::glm assimp::assimp Kraken)
