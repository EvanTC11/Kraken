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
find_package(Stb REQUIRED)

set(SRC_DIR "src")
file(GLOB SRCS
        "${SRC_DIR}/*.cpp"
        "${SRC_DIR}/*.h"
)

add_executable(Sandbox ${SRCS})
target_compile_features(Sandbox PRIVATE cxx_std_23)

target_include_directories(Sandbox PRIVATE ${Kraken_DIR}/src)

target_compile_definitions(Sandbox PRIVATE SANDBOX_TEXTURE_SHADER_PATH="${CMAKE_CURRENT_SOURCE_DIR}/res/cube.shader")
target_compile_definitions(Sandbox PRIVATE SANDBOX_STATIC_SHADER_PATH="${CMAKE_CURRENT_SOURCE_DIR}/res/square.shader")
target_compile_definitions(Sandbox PRIVATE SANDBOX_SQUARE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/res/square.obj")
target_compile_definitions(Sandbox PRIVATE SANDBOX_CUBE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/res/cube.obj")
target_compile_definitions(Sandbox PRIVATE SANDBOX_MOUNTAIN_PATH="${CMAKE_CURRENT_SOURCE_DIR}/res/mountain.jpg")

if (WIN32)
    target_compile_definitions(Sandbox PRIVATE WIN32_LEAN_AND_MEAN)
endif()

target_link_libraries(Sandbox GLEW::GLEW glfw OpenGL::GL glm::glm assimp::assimp Kraken)
