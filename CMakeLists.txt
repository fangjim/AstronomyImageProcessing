cmake_minimum_required(VERSION 3.18)

# Set CUDA host compiler to use conda's GCC if in conda environment
if(DEFINED ENV{CONDA_PREFIX})
    set(CMAKE_CUDA_HOST_COMPILER "$ENV{CONDA_PREFIX}/bin/x86_64-conda-linux-gnu-gcc" CACHE FILEPATH "CUDA host compiler")
    message(STATUS "Using conda GCC for CUDA: ${CMAKE_CUDA_HOST_COMPILER}")
endif()

# Set CUDA architectures BEFORE project() call to avoid CMake error
# Common values:
#   60, 61 - Pascal (GTX 10xx)
#   70, 75 - Volta/Turing (RTX 20xx)
#   80, 86 - Ampere (RTX 30xx)
#   89, 90 - Ada/Hopper (RTX 40xx)
if(NOT DEFINED CMAKE_CUDA_ARCHITECTURES)
    set(CMAKE_CUDA_ARCHITECTURES "60;70;75;80;86;89")
endif()

project(AstronomyImageProcessing LANGUAGES CXX CUDA)

# Export compile commands for IntelliSense
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set CUDA standard
set(CMAKE_CUDA_STANDARD 14)
set(CMAKE_CUDA_STANDARD_REQUIRED ON)

# Find required packages
find_package(CUDA REQUIRED)
find_package(CUDAToolkit REQUIRED)

# Find CFITSIO
find_path(CFITSIO_INCLUDE_DIR fitsio.h
    PATHS /usr/include /usr/local/include
)
find_library(CFITSIO_LIBRARY NAMES cfitsio
    PATHS /usr/lib /usr/local/lib /usr/lib/x86_64-linux-gnu
)

if(NOT CFITSIO_INCLUDE_DIR OR NOT CFITSIO_LIBRARY)
    message(FATAL_ERROR "CFITSIO not found. Please install libcfitsio-dev")
endif()

message(STATUS "CFITSIO include: ${CFITSIO_INCLUDE_DIR}")
message(STATUS "CFITSIO library: ${CFITSIO_LIBRARY}")

# Include directories
include_directories(
    ${PROJECT_SOURCE_DIR}/include
    ${CFITSIO_INCLUDE_DIR}
    ${CUDA_INCLUDE_DIRS}
)

# Source files
set(SOURCES
    src/fits_io.cpp
    src/memory_manager.cpp
    src/preprocessing.cpp
    src/main.cpp
)

# CUDA source files
set(CUDA_SOURCES
    src/cuda/fft_processor.cu
)

# Create executable
add_executable(astro_process ${SOURCES} ${CUDA_SOURCES})

# CUDA architectures are already set globally above
set_target_properties(astro_process PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
)

# Link libraries
target_link_libraries(astro_process
    ${CFITSIO_LIBRARY}
    CUDA::cudart
    CUDA::cufft
)

# Enable testing
enable_testing()

# Find Google Test (or fetch it if not found)
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    message(STATUS "Google Test not found, fetching from GitHub...")
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.12.1
    )
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

# Test for FITS I/O
add_executable(test_fits_io tests/test_fits_io.cpp src/fits_io.cpp)
target_link_libraries(test_fits_io 
    ${CFITSIO_LIBRARY}
    GTest::gtest_main
)
add_test(NAME FitsIOTest COMMAND test_fits_io)

# Test for Memory Manager
add_executable(test_memory_manager tests/test_memory_manager.cpp src/memory_manager.cpp)
set_target_properties(test_memory_manager PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
)
target_link_libraries(test_memory_manager 
    CUDA::cudart
    GTest::gtest_main
)
add_test(NAME MemoryManagerTest COMMAND test_memory_manager)

# Automatic test discovery
include(GoogleTest)
gtest_discover_tests(test_fits_io)
gtest_discover_tests(test_memory_manager)

# Installation
install(TARGETS astro_process DESTINATION bin)

# Print build configuration
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "CUDA compiler: ${CMAKE_CUDA_COMPILER}")
