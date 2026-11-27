# CMake required
cmake_minimum_required(VERSION 3.7)

# C++ configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(
    RemoteObjectDetector
    VERSION 1.15.0000
    LANGUAGES C CXX
)
enable_testing() # Required for ctest (CI/CD)


# Installation
set(INSTALL_DESTINATION_PREFIX
    "${CMAKE_CURRENT_LIST_DIR}/BIN"
)
set(CMAKE_INSTALL_PREFIX
    "${INSTALL_DESTINATION_PREFIX}"
)
set_property(GLOBAL PROPERTY COMPONENTS_INSTALL_PATH ${INSTALL_DESTINATION_PREFIX})

add_subdirectory(ComponentsSystem)

COMPONENTS_CCR_ENABLE_LTO()

# Build options (for making on target device)
option (ROD_BUILD_MANAGE_PANEL OFF)
option (ROD_BUILD_DETECTOR ON)
option (ROD_BUILD_SERVER OFF)

set( ROD_DATA_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/DATA" )

find_package(boost_system REQUIRED)
find_package(boost_program_options REQUIRED)
COMPONENTS_CCR_DEFINE_PROJECT(${PROJECT_NAME} ${PROJECT_VERSION} 3rdparty Libraries Apps)
