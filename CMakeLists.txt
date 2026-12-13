cmake_minimum_required(VERSION 4.4)
project(platformerSDL C)

set(CMAKE_C_STANDARD 23)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# This assumes the SDL source is available in vendored/SDL
add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)

# This assumes the SDL_image source is available in vendored/SDL_image
add_subdirectory(vendored/SDL_image EXCLUDE_FROM_ALL)



add_executable(platformerSDL main.c
        entities/player.c
        entities/player.h
        engine/texture_loading.c
        engine/texture_loading.h
        engine/input.c
        engine/input.h)

target_link_libraries(platformerSDL PRIVATE SDL3::SDL3 SDL3_image::SDL3_image)

# Copy Assets folder to build directory
add_custom_command(TARGET platformerSDL POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:platformerSDL>/assets)
