cmake_minimum_required(VERSION 4.1)
project(AV2ModelagemHierarquica)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(AV2ModelagemHierarquica
        main.cpp
        /home/unir3/external/glad/src/glad.c


)

target_include_directories(AV2ModelagemHierarquica PRIVATE
        /home/unir3/external/glad/include
)

target_link_libraries(AV2ModelagemHierarquica PRIVATE
        OpenGL::GL
        glfw
)