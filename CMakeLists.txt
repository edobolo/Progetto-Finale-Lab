cmake_minimum_required(VERSION 3.16)
project(progetto_finale LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#librerie grafiche
find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

add_executable(${PROJECT_NAME}
    src/funzione.cpp
    src/discesa.cpp
    src/mesh.cpp
    src/render.cpp
    src/input_cli.cpp
    src/main.cpp
)

target_compile_options(${PROJECT_NAME} PRIVATE -O2)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/extern/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    OpenGL::GL
    glfw
)
