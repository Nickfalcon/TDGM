#https://github.com/meemknight/raylibCmakeSetup
#Version 1.0.0

cmake_minimum_required(VERSION 3.16...4.3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# !!!!Build with -DPRODUCTION_BUILD=ON to ship the game
option(PRODUCTION_BUILD "Make this a production build" OFF)
#delete the out folder after changing if visual studio doesn recognize the change!

set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE) #link time optimization

# Ensure raylib is built as static libraries
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build Raylib as static libraries" FORCE)




project(TDGM)


if(MSVC) 
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
add_compile_options(/arch:AVX2) #make sure SIMD optimizations take place
endif()


#Add raylib, and here you would add other libraries if needed!
add_subdirectory(thirdparty/raylib-6.2)

# Dear ImGui
add_library(imgui STATIC
    thirdparty/imgui/imgui.cpp
    thirdparty/imgui/imgui_demo.cpp
    thirdparty/imgui/imgui_draw.cpp
    thirdparty/imgui/imgui_tables.cpp
    thirdparty/imgui/imgui_widgets.cpp
)

target_include_directories(imgui PUBLIC
    thirdparty/imgui
)

# rlImGui
add_library(rlimgui STATIC
    thirdparty/rlImGui/rlImGui.cpp
)

target_include_directories(rlimgui PUBLIC
    thirdparty/rlImGui
)

target_link_libraries(rlimgui PUBLIC
    raylib_static
    imgui
)


# MY_SOURCES is defined to be a list of all the source files for my game 
# The framework
file(GLOB FRAMEWORK_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/TDGM/*.cpp")
add_library(tdgm_framework STATIC ${FRAMEWORK_SOURCES})
target_include_directories(tdgm_framework PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(tdgm_framework PUBLIC raylib_static imgui rlimgui)
target_compile_definitions(tdgm_framework PUBLIC PRODUCTION_BUILD=$<BOOL:${PRODUCTION_BUILD}>)

if(MSVC)
    target_compile_definitions(tdgm_framework PUBLIC _CRT_SECURE_NO_WARNINGS)
endif()

# Makes one game from the .cpp files directly inside a folder
function(add_tdgm_game name folder)
    file(GLOB sources CONFIGURE_DEPENDS "${folder}/*.cpp")
    add_executable(${name} ${sources})
    target_link_libraries(${name} PRIVATE tdgm_framework)

    if(PRODUCTION_BUILD)
        target_compile_definitions(${name} PRIVATE RESOURCES_PATH="./resources/")
        if(EXISTS "${folder}/resources" OR EXISTS "${folder}/../resources")
            if(EXISTS "${folder}/resources")
                set(resources "${folder}/resources")
            else()
                set(resources "${folder}/../resources")
            endif()
            add_custom_command(TARGET ${name} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_directory
                    "${resources}" "$<TARGET_FILE_DIR:${name}>/resources")
        endif()
    else()
        if(EXISTS "${folder}/resources")
            target_compile_definitions(${name} PRIVATE RESOURCES_PATH="${folder}/resources/")
        else()
            target_compile_definitions(${name} PRIVATE RESOURCES_PATH="${folder}/../resources/")
        endif()
    endif()
endfunction()

add_tdgm_game(${CMAKE_PROJECT_NAME} "${CMAKE_CURRENT_SOURCE_DIR}/src")
add_tdgm_game(raycaster "${CMAKE_CURRENT_SOURCE_DIR}/examples/raycaster")