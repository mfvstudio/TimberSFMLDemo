cmake_minimum_required(VERSION 4.0)
project(sfmlDemo)

set(CMAKE_CXX_STANDARD 23)
# Set the default output directory for executable targets
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

find_package(SFML 3.0.2 COMPONENTS Graphics Window System Audio REQUIRED) # Adjust SFML version if needed

set(ASSET_DIR "${CMAKE_CURRENT_SOURCE_DIR}/assets") #sets var to ref path
set(ASSET_DEST "${CMAKE_BINARY_DIR}")
file(COPY "${ASSET_DIR}" DESTINATION "${ASSET_DEST}")

add_executable(sfmlDemo src/main.cpp
        src/AssetLoader.cpp
        src/AssetLoader.h)

target_link_libraries(sfmlDemo PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio) # Link the specific components you need