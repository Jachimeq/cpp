cmake_minimum_required(VERSION 3.20)
project(FolderTreePro VERSION 1.0.0 LANGUAGES CXX C)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Concurrent)

# Enable Qt6 automoc
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src/cpp)

# Rust integration
# include(ExternalProject)
# ExternalProject_Add(
#     rust_ai_module
#     SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src/rust
#     CONFIGURE_COMMAND ""
#     BUILD_COMMAND cargo build --release
#     INSTALL_COMMAND ""
#     BUILD_ALWAYS ON
# )

# Create library for Rust FFI
# add_library(rust_ffi STATIC IMPORTED)
# set_target_properties(rust_ffi PROPERTIES
#     IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/src/rust/target/release/librust_ai_module.a
# )
# add_dependencies(rust_ffi rust_ai_module)

# Source files
set(SOURCES
    src/cpp/main.cpp
    src/cpp/MainWindow.cpp
    src/cpp/FileSystemScanner.cpp
    src/cpp/TreeModel.cpp
    src/cpp/FolderClassifier.cpp
    src/cpp/SettingsManager.cpp
    src/cpp/AuditEngine.cpp
    src/cpp/FolderTreeWidget.cpp
    src/cpp/ControlPanel.cpp
    src/cpp/SearchWidget.cpp
    src/cpp/SettingsDialog.cpp
    src/cpp/ProgressDialog.cpp
)

set(HEADERS
    include/MainWindow.h
    include/FileSystemScanner.h
    include/TreeModel.h
    include/FolderClassifier.h
    include/SettingsManager.h
    include/AuditEngine.h
    include/FolderTreeWidget.h
    include/ControlPanel.h
    include/SearchWidget.h
    include/SettingsDialog.h
    include/ProgressDialog.h
    include/types.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(${PROJECT_NAME}
    Qt6::Core
    Qt6::Widgets
    Qt6::Concurrent
)

# Compiler flags
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Install target
install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# CPack for packaging
set(CPACK_PACKAGE_NAME "FolderTreePro")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "AI-powered folder organization and classification tool")
set(CPACK_PACKAGE_VENDOR "FolderTree Pro Team")

if(WIN32)
    set(CPACK_GENERATOR "NSIS")
elseif(APPLE)
    set(CPACK_GENERATOR "DragNDrop")
else()
    set(CPACK_GENERATOR "DEB")
endif()

include(CPack)