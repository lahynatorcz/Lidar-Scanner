cmake_minimum_required(VERSION 3.28)
project(jetbrainsproject C)
set(CMAKE_C_STANDARD 11)

# Přidání složky include do include paths
include_directories(${CMAKE_SOURCE_DIR}/include)

# Přidání složky lib pro linkování knihoven
link_directories(${CMAKE_SOURCE_DIR}/lib)

add_executable(jetbrainsproject main.c)

# Link only the correct SDK import library for your architecture
# If you are building 64-bit, use HPS3D160_SDK_X64.lib; for 32-bit, use HPS3D160_SDK_X86.lib
# Adjust the following line if you are building for 32-bit

target_link_libraries(jetbrainsproject PRIVATE HPS3D160_SDK_X64.lib)

