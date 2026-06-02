cmake_minimum_required(VERSION 3.12)
project(CorexStudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

# Configure ultra-fast Release optimization profile
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Threads REQUIRED)
find_package(glfw3 REQUIRED)

# Volatile macro setting: Instructs GLFW not to include standard Vulkan headers statically
add_compile_definitions(GLFW_INCLUDE_NONE)

add_executable(CorexStudio
        CorexStudio.cpp
        # Drop volk.c directly into your local directory or configure it as an include
        # volk.c
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(CorexStudio PRIVATE -O3 -march=native -flto)
    target_link_options(CorexStudio PRIVATE -flto)
endif()

target_include_directories(CorexStudio PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Link threads, the window shell, and system dynamic runtime loading libraries (-ldl)
target_link_libraries(CorexStudio PRIVATE
        Threads::Threads
        glfw
        ${CMAKE_DL_LIBS}
)