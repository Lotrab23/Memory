cmake_minimum_required(VERSION 4.3)
project(Memory)

set(CMAKE_CXX_STANDARD 20)


include_directories(${PROJECT_SOURCE_DIR}/Dependencies/GLFW/include)
include_directories(${PROJECT_SOURCE_DIR}/Dependencies/GLAD/include)
include_directories(${PROJECT_SOURCE_DIR}/Dependencies)
link_directories(${PROJECT_SOURCE_DIR}/Dependencies/GLFW/lib-mingw-w64)

add_executable(Memory
        main.cpp
        ${PROJECT_SOURCE_DIR}/Dependencies/GLAD/src/gl.c
        MemoryCard.cpp
        MemoryCard.h
        InitClass.cpp
        InitClass.h
        GameManager.cpp
        GameManager.h
)

target_link_libraries(Memory glfw3 opengl32 gdi32)

add_custom_command(TARGET Memory POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/Res"
        "$<TARGET_FILE_DIR:Memory>/Res"
)