cmake_minimum_required(VERSION 3.13)

project(EVClassGuard)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(LLVM REQUIRED CONFIG)

message(STATUS "LLVM Version: ${LLVM_PACKAGE_VERSION}")

add_definitions(${LLVM_DEFINITIONS})

add_library(EVClassGuard MODULE EVClassGuard.cpp)

target_include_directories(EVClassGuard
    SYSTEM PRIVATE ${LLVM_INCLUDE_DIRS}
)

set_target_properties(EVClassGuard PROPERTIES
    PREFIX ""
)

if(LLVM_LINK_LLVM_DYLIB)
    target_link_libraries(EVClassGuard PRIVATE LLVM)
else()
    llvm_map_components_to_libnames(LLVM_LIBS
        Core
        Passes
        Support
    )
    target_link_libraries(EVClassGuard PRIVATE ${LLVM_LIBS})
endif()

