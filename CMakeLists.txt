cmake_minimum_required(VERSION 3.10)
project(BreakoutCpp VERSION 1.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Explicitly list components — required by your Homebrew SFML 3 install
find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

# Bundle resources into the app
set(ASSETS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/assets)

add_executable(Breakout MACOSX_BUNDLE
    src/main.cpp
    src/Game.cpp
    src/Paddle.cpp
    src/Ball.cpp
    src/Brick.cpp
    ${ASSETS_DIR}/Breakout.icns
)

# Tell macOS this is the app’s icon
set_target_properties(Breakout PROPERTIES
    MACOSX_BUNDLE_ICON_FILE Breakout.icns
)

# Put the .icns in the bundle's Resources folder
set_source_files_properties(${ASSETS_DIR}/Breakout.icns PROPERTIES
    MACOSX_PACKAGE_LOCATION "Resources"
)

# Copy assets into the app bundle Resources
add_custom_command(TARGET Breakout POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_BUNDLE_DIR:Breakout>/Contents/Resources/assets
)

target_include_directories(Breakout PRIVATE include)

find_library(COREFOUNDATION_FRAMEWORK CoreFoundation)

# Link against SFML modules
target_link_libraries(Breakout PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    ${COREFOUNDATION_FRAMEWORK}
)

# Install rule: install the .app into /Applications
install(TARGETS Breakout BUNDLE DESTINATION /Applications)
