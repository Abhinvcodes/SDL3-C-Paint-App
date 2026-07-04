cmake_minimum_required(VERSION 3.16)
project(hello C)

# Set standard C11
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# On Linux, these ensure your binary and the built libSDL3.so sit nicely together
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# Optional but highly recommended for Linux: 
# This tells the executable to look for libSDL3.so in the relative 'lib' folder 
# next to it, making the build folder fully portable/runnable.
set(CMAKE_INSTALL_RPATH "$ORIGIN/../lib")

# Disable everything you don't need for a simple paint app
set(SDL_AUDIO OFF CACHE BOOL "" FORCE)
set(SDL_JOYSTICK OFF CACHE BOOL "" FORCE)
set(SDL_HAPTIC OFF CACHE BOOL "" FORCE)
set(SDL_HIDAPI OFF CACHE BOOL "" FORCE)
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)

# Add the vendored SDL3 source code
# Now add SDL safely without it crying about missing audio/controller libraries
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# Create the executable (WIN32 removed)
add_executable(hello src/main.c src/canvas.c src/app.c src/main.c src/tool.c)

# Link to SDL3
target_link_libraries(hello PRIVATE SDL3::SDL3)