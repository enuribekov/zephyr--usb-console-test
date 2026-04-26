# Minimum version of CMake required
cmake_minimum_required(VERSION 3.20.0)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find the Zephyr package, which pulls in the build system
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

# Define the project name
project(usb_blinky_console)

# Add your source files (assuming your code is in src/main.c)
target_sources(app PRIVATE src/main.c)
