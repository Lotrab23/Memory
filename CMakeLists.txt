cmake_minimum_required(VERSION 4.3)
project(Memory)

set(CMAKE_CXX_STANDARD 20)


include_directories(${PROJECT_SOURCE_DIR}/Dependencies/GLFW/include)
include_directories(${PROJECT_SOURCE_DIR}/Dependencies/GLAD/include)
include_directories(${PROJECT_SOURCE_DIR}/Dependencies)
link_directories(${PROJECT_SOURCE_DIR}/Dependencies/GLFW/lib-mingw-w64)

set(IMGUI_DIR Dependencies/imgui)


add_executable(Memory
        main.cpp
        ${PROJECT_SOURCE_DIR}/Dependencies/GLAD/src/gl.c
        MemoryCard.cpp
        MemoryCard.h
        InitClass.cpp
        InitClass.h
        GameManager.cpp
        GameManager.h

        # Core ImGui source files
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
        ${IMGUI_DIR}/imgui_demo.cpp

        # GLFW + OpenGL3 backend source files
        ${IMGUI_DIR}/imgui_impl_glfw.cpp
        ${IMGUI_DIR}/imgui_impl_opengl3.cpp
)

target_link_libraries(Memory glfw3 opengl32 gdi32)

target_include_directories(Memory PRIVATE
        ${IMGUI_DIR}
        ${IMGUI_DIR}/backends
)

add_custom_command(TARGET Memory POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/Res"
        "$<TARGET_FILE_DIR:Memory>/Res"
)