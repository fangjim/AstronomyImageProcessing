#!/bin/bash
# Demo Script for Astronomy Image Processing Suite
# This demonstrates basic functionality with the ROSAT PSPC FITS image

set -e  # Exit on error

# Check if conda environment is active
ENV_NAME="astro-processing"
if [[ "$CONDA_DEFAULT_ENV" != "$ENV_NAME" ]]; then
    echo "================================================"
    echo "⚠️  Conda environment not active!"
    echo "================================================"
    echo ""
    echo "Please activate the environment first:"
    echo "  conda activate $ENV_NAME"
    echo ""
    echo "If the environment doesn't exist, create it with:"
    echo "  ./setup_env.sh"
    echo ""
    exit 1
fi

# Add CUDA to PATH if not already there
export PATH=/usr/local/cuda/bin:$PATH
export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH

# Use conda environment compilers
export CC=$CONDA_PREFIX/bin/x86_64-conda-linux-gnu-gcc
export CXX=$CONDA_PREFIX/bin/x86_64-conda-linux-gnu-g++

echo "================================================"
echo "Astronomy Image Processing Suite - Quick Demo"
echo "================================================"
echo ""
echo "Using conda environment: $CONDA_DEFAULT_ENV"
echo "GCC version: $(${CC} --version | head -1)"
echo ""

# Colors for output
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Check if executable exists
if [ ! -f "build/astro_process" ]; then
    echo -e "${YELLOW}Building the project...${NC}"
    mkdir -p build
    cd build
    # CMake will use CC and CXX from environment
    cmake .. -DCMAKE_BUILD_TYPE=Release
    make -j$(nproc)
    cd ..
    echo -e "${GREEN}✓ Build complete${NC}"
    echo ""
fi

# Check if input FITS file exists
INPUT_FITS="rosat_pspc_rdf2_3_bk1.fits"
if [ ! -f "$INPUT_FITS" ]; then
    echo -e "${YELLOW}Error: $INPUT_FITS not found${NC}"
    exit 1
fi

echo -e "${BLUE}Input file: $INPUT_FITS (ROSAT PSPC X-ray image)${NC}"
echo ""

# Create output directory
OUTPUT_DIR="demo_output"
mkdir -p $OUTPUT_DIR

echo "================================================"
echo "Demo 1: Lowpass Filtering (Remove High-Freq Noise)"
echo "================================================"
./build/astro_process $INPUT_FITS $OUTPUT_DIR/rosat_lowpass.fits --filter lowpass --cutoff 0.1
echo ""

echo "================================================"
echo "Demo 2: Highpass Filtering (Edge Enhancement)"
echo "================================================"
./build/astro_process $INPUT_FITS $OUTPUT_DIR/rosat_highpass.fits --filter highpass --cutoff 0.05
echo ""

echo "================================================"
echo "Demo 3: Bandpass Filtering (Specific Frequency Range)"
echo "================================================"
./build/astro_process $INPUT_FITS $OUTPUT_DIR/rosat_bandpass.fits --filter bandpass --cutoff 0.1
echo ""

echo -e "${GREEN}================================================${NC}"
echo -e "${GREEN}Demo Complete!${NC}"
echo -e "${GREEN}================================================${NC}"
echo ""
echo "Output files created in $OUTPUT_DIR/:"
ls -lh $OUTPUT_DIR/*.fits
echo ""
echo "Next steps:"
echo "  1. View the FITS files with ds9, fv, or Python:"
echo "     ds9 $INPUT_FITS $OUTPUT_DIR/*.fits &"
echo ""
echo "  2. Compare original vs processed images in Python:"
echo "     python3 view_results.py"
echo ""
echo "  3. Run unit tests:"
echo "     cd build && ctest --verbose"
echo ""
