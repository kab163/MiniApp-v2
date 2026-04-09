cmake_minimum_required(VERSION 3.23)
project(MiniTSP VERSION 1.0.0 LANGUAGES CXX)

# C++20 REQUIRED (Umpire constraint)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra -pedantic")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Options
option(BUILD_TESTS "Build unit tests" ON)

# Must set BEFORE add_subdirectory(tpl/umpire)
set(BLT_CXX_STD "c++20" CACHE STRING "C++ standard")

# Disable Umpire optional components to speed up build
set(UMPIRE_ENABLE_TESTS OFF CACHE BOOL "Disable Umpire tests")
set(UMPIRE_ENABLE_EXAMPLES OFF CACHE BOOL "Disable Umpire examples")
set(UMPIRE_ENABLE_BENCHMARKS OFF CACHE BOOL "Disable Umpire benchmarks")
set(UMPIRE_ENABLE_CUDA OFF CACHE BOOL "Disable CUDA support")
set(UMPIRE_ENABLE_HIP OFF CACHE BOOL "Disable HIP support")
set(UMPIRE_ENABLE_SYCL OFF CACHE BOOL "Disable SYCL support")
set(UMPIRE_ENABLE_OPENMP_TARGET OFF CACHE BOOL "Disable OpenMP target")

# Add Umpire (includes BLT automatically)
add_subdirectory(tpl/umpire)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/include
)

# Library target
add_library(tsp_lib
    src/City.cpp
    src/Tour.cpp
    src/HeldKarpSolver.cpp
    src/DistanceMatrix.cpp
    src/UmpireAllocators.cpp
)

target_include_directories(tsp_lib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(tsp_lib PUBLIC umpire)
target_compile_definitions(tsp_lib PUBLIC USE_UMPIRE)

# Executable
add_executable(tsp_solver apps/tsp_main.cpp)
target_link_libraries(tsp_solver PRIVATE tsp_lib)

# Tests
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Install rules
install(TARGETS tsp_lib tsp_solver
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/tsp DESTINATION include)
