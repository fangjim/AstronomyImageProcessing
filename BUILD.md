# Build Instructions

This guide walks you through building and testing the Astronomy Image Processing Suite.

## Quick Start

```bash
# Install dependencies (Ubuntu/Debian)
sudo apt-get update
sudo apt-get install -y build-essential cmake libcfitsio-dev git

# Build the project
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Run tests
ctest --verbose

# Create test data
cd ..
python3 create_test_fits.py test_input.fits 2048

# Process an image
./build/astro_process test_input.fits test_output.fits --filter lowpass --cutoff 0.1
```

## Detailed Build Instructions

### 1. Prerequisites

#### CUDA Toolkit
You need CUDA 11.0 or later. Check your installation:
```bash
nvcc --version
nvidia-smi
```

If CUDA is not installed, download from: https://developer.nvidia.com/cuda-downloads

#### CFITSIO Library
```bash
# Ubuntu/Debian
sudo apt-get install libcfitsio-dev

# Check installation
dpkg -L libcfitsio-dev | grep fitsio.h
```

#### CMake
```bash
# Ubuntu/Debian
sudo apt-get install cmake

# Verify version (need 3.18+)
cmake --version
```

### 2. Configure Build

```bash
mkdir build
cd build

# Basic configuration
cmake ..

# Release build (optimized)
cmake .. -DCMAKE_BUILD_TYPE=Release

# Debug build (with symbols)
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Specify CUDA architecture for your GPU
cmake .. -DCMAKE_CUDA_ARCHITECTURES="86"  # For RTX 3080/3090
```

**Common CUDA architectures:**
- `60` - Pascal (GTX 1060, 1070, 1080)
- `61` - Pascal (GTX 1050, 1050 Ti)
- `70` - Volta (Tesla V100)
- `75` - Turing (RTX 2060, 2070, 2080, GTX 1660)
- `80` - Ampere (A100)
- `86` - Ampere (RTX 3060, 3070, 3080, 3090)
- `89` - Ada Lovelace (RTX 4090)

Check your GPU's compute capability:
```bash
nvidia-smi --query-gpu=compute_cap --format=csv
```

### 3. Build

```bash
# Build main program and tests
make -j$(nproc)

# Build only main program
make astro_process

# Build only tests
make test_fits_io
make test_memory_manager
```

### 4. Run Tests

```bash
# Run all tests
ctest --verbose

# Run specific test
./test_fits_io
./test_memory_manager
```

## Creating Test Data

### Using Python (Recommended)

Requires `astropy` and `numpy`:
```bash
pip install astropy numpy

# Create 2048x2048 test image
python3 ../create_test_fits.py test_image.fits 2048

# Create smaller 512x512 test image
python3 ../create_test_fits.py small_test.fits 512
```

### Using ds9 or other tools

You can also use astronomical image viewers like ds9 to create or view FITS files.

## Running the Program

### Basic Usage

```bash
./astro_process input.fits output.fits
```

### With Filter Options

```bash
# Lowpass filter (smooth, remove high frequencies)
./astro_process input.fits output_lowpass.fits --filter lowpass --cutoff 0.1

# Highpass filter (sharpen, remove low frequencies)
./astro_process input.fits output_highpass.fits --filter highpass --cutoff 0.2

# Bandpass filter (keep middle frequencies)
./astro_process input.fits output_bandpass.fits --filter bandpass --cutoff 0.15
```

### Cutoff Frequency Guide

The `--cutoff` parameter ranges from 0.0 to 1.0:
- **0.05** - Very aggressive filtering (smooth/very sharp)
- **0.1** - Moderate filtering (recommended default)
- **0.2** - Light filtering
- **0.5** - Minimal filtering

## Troubleshooting

### CMake can't find CFITSIO

```bash
# Find CFITSIO location
dpkg -L libcfitsio-dev | grep -E '(lib|include)'

# Manually specify paths
cmake .. \
  -DCFITSIO_INCLUDE_DIR=/usr/include \
  -DCFITSIO_LIBRARY=/usr/lib/x86_64-linux-gnu/libcfitsio.so
```

### CUDA Out of Memory

```bash
# Check GPU memory
nvidia-smi

# Process smaller images or free GPU memory
sudo fuser -v /dev/nvidia*
```

### Compilation Errors

```bash
# Check CUDA/GCC compatibility
nvcc --version
gcc --version

# CUDA 11.x requires GCC 9.x or 10.x
# Install compatible GCC if needed
sudo apt-get install gcc-10 g++-10
export CC=gcc-10
export CXX=g++-10
```

### Runtime Errors

```bash
# Verify CUDA installation
./astro_process --help

# Check for missing libraries
ldd ./astro_process
```

## Performance Profiling

### NVIDIA Nsight Systems
```bash
# Profile complete execution
nsys profile --stats=true ./astro_process input.fits output.fits

# Generate report
nsys stats report1.qdrep
```

### NVIDIA Nsight Compute
```bash
# Detailed kernel analysis
ncu --set full ./astro_process input.fits output.fits

# Profile specific kernel
ncu --kernel-name applyFrequencyFilter ./astro_process input.fits output.fits
```

## Installation

```bash
# Install to /usr/local/bin
sudo make install

# Now you can run from anywhere
astro_process input.fits output.fits
```

## Uninstallation

```bash
# From build directory
sudo make uninstall
```

## Clean Build

```bash
# Remove build directory
cd ..
rm -rf build

# Start fresh
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## Additional Resources

- CFITSIO Documentation: https://heasarc.gsfc.nasa.gov/fitsio/
- CUDA Programming Guide: https://docs.nvidia.com/cuda/cuda-c-programming-guide/
- cuFFT Library: https://docs.nvidia.com/cuda/cufft/
