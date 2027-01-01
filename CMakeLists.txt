cmake_minimum_required(VERSION 3.20)

project(pactra
    VERSION 0.1.0
    DESCRIPTION "A Linux package update tracking and reporting utility"
    LANGUAGES CXX
)

add_executable(${PROJECT_NAME}
    src/main.cpp
)

add_library(pactra_core STATIC
    src/AptParser.cpp
    src/UpgradeTransaction.cpp
    src/UpgradeReporter.cpp
)

target_include_directories(pactra_core PUBLIC include)

target_compile_features(pactra_core PUBLIC cxx_std_20)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_compile_options(pactra_core PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    PACTRA_VERSION="${PROJECT_VERSION}"
)

target_link_libraries(${PROJECT_NAME} PRIVATE pactra_core)

include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)   