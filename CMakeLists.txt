cmake_minimum_required(VERSION 3.10)
project(CorexStudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Make sure repo root is on the include path so the bundled volk.h is used
include_directories(${CMAKE_SOURCE_DIR})

find_package(Vulkan REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW REQUIRED glfw3)
find_package(Threads REQUIRED)

add_executable(CorexStudio CorexStudio.cpp)

target_include_directories(CorexStudio PRIVATE ${GLFW_INCLUDE_DIRS})

target_link_libraries(CorexStudio PRIVATE Vulkan::Vulkan ${GLFW_LIBRARIES} Threads::Threads)
