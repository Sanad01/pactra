cmake_minimum_required(VERSION 3.20)

project(pactra
    VERSION 0.1.0
    DESCRIPTION "A Linux package update tracking and reporting utility"
    LANGUAGES CXX
)

add_executable(pactra
    src/main.cpp
    src/AptParser.cpp
    src/UpgradeTransaction.cpp
    src/UpgradeReporter.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE include)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    PACTRA_VERSION="${PROJECT_VERSION}"
)

include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)