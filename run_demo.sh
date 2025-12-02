#!/bin/bash
# Complete demo script for astronomy image processing

set -e  # Exit on error

# Colors for output
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo "======================================"
echo "  Astronomy Image Processing Demo"
echo "======================================"
echo ""

# Get input file from argument or use default
INPUT_FILE="${1:-demo/rosat_pspc_rdf2_3_bk1.fits}"

# Create output directory
mkdir -p demo_output

# Check if demo file exists
if [ ! -f "$INPUT_FILE" ]; then
    echo "Error: $INPUT_FILE not found!"
    echo "Usage: $0 [input.fits]"
    exit 1
fi

echo -e "${BLUE}Input Image:${NC} $INPUT_FILE"
echo -e "${BLUE}Output Directory:${NC} demo_output/"
echo ""

# Build if needed
if [ ! -f "build/astro_process" ]; then
    echo -e "${YELLOW}Building project...${NC}"
    export PATH=/usr/local/cuda/bin:$PATH
    export CC=/home/jim/miniconda3/envs/astro-processing/bin/x86_64-conda-linux-gnu-gcc
    export CXX=/home/jim/miniconda3/envs/astro-processing/bin/x86_64-conda-linux-gnu-c++
    cmake -B build -S . \
        -DCMAKE_CUDA_COMPILER=/usr/local/cuda/bin/nvcc \
        -DCMAKE_CUDA_HOST_COMPILER=/home/jim/miniconda3/envs/astro-processing/bin/x86_64-conda-linux-gnu-gcc \
        > /dev/null 2>&1
    cmake --build build -j$(nproc) > /dev/null 2>&1
    echo -e "${GREEN}✓ Build complete${NC}"
    echo ""
fi

# Run different processing modes
echo -e "${BLUE}[1/3] Lowpass Filter + ROI Detection${NC}"
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
./build/astro_process \
    "$INPUT_FILE" \
    demo_output/lowpass_filtered.fits \
    --filter lowpass \
    --cutoff 0.1 \
    --roi \
    --threshold 3.0 \
    --catalog demo_output/lowpass_features.txt \
    2>&1 | grep -E "Time:|features|regions"
echo ""

echo -e "${BLUE}[2/3] Highpass Filter + ROI Detection${NC}"
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
./build/astro_process \
    "$INPUT_FILE" \
    demo_output/highpass_filtered.fits \
    --filter highpass \
    --cutoff 0.15 \
    --roi \
    --threshold 5.0 \
    --catalog demo_output/highpass_features.txt \
    2>&1 | grep -E "Time:|features|regions"
echo ""

echo -e "${BLUE}[3/3] Bandpass Filter + ROI Detection${NC}"
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
./build/astro_process \
    "$INPUT_FILE" \
    demo_output/bandpass_filtered.fits \
    --filter bandpass \
    --cutoff 0.12 \
    --roi \
    --threshold 4.0 \
    --catalog demo_output/bandpass_features.txt \
    2>&1 | grep -E "Time:|features|regions"
echo ""

echo ""
echo -e "${BLUE}Generating Visualizations...${NC}"
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"

# Generate visualizations
python visualize_quick.py \
    "$INPUT_FILE" \
    demo_output/lowpass_filtered.fits \
    demo_output/lowpass_features.txt \
    > /dev/null 2>&1
mv demo_output/lowpass_filtered_visualization.png demo_output/lowpass_visualization.png 2>/dev/null || true
echo -e "${GREEN}✓${NC} Lowpass visualization saved"

python visualize_quick.py \
    "$INPUT_FILE" \
    demo_output/highpass_filtered.fits \
    demo_output/highpass_features.txt \
    > /dev/null 2>&1
mv demo_output/highpass_filtered_visualization.png demo_output/highpass_visualization.png 2>/dev/null || true
echo -e "${GREEN}✓${NC} Highpass visualization saved"

python visualize_quick.py \
    "$INPUT_FILE" \
    demo_output/bandpass_filtered.fits \
    demo_output/bandpass_features.txt \
    > /dev/null 2>&1
mv demo_output/bandpass_filtered_visualization.png demo_output/bandpass_visualization.png 2>/dev/null || true
echo -e "${GREEN}✓${NC} Bandpass visualization saved"

echo ""
echo "======================================"
echo -e "${GREEN}  Demo Complete!${NC}"
echo "======================================"
echo ""
echo "Output files in demo_output/:"
echo ""
echo "Filtered Images (FITS):"
echo "  • lowpass_filtered.fits"
echo "  • highpass_filtered.fits"
echo "  • bandpass_filtered.fits"
echo ""
echo "Feature Catalogs:"
echo "  • lowpass_features.txt  ($(grep -v '^#' demo_output/lowpass_features.txt 2>/dev/null | wc -l) objects detected)"
echo "  • highpass_features.txt ($(grep -v '^#' demo_output/highpass_features.txt 2>/dev/null | wc -l) objects detected)"
echo "  • bandpass_features.txt ($(grep -v '^#' demo_output/bandpass_features.txt 2>/dev/null | wc -l) objects detected)"
echo ""
echo "Visualizations (PNG):"
echo "  • lowpass_visualization.png"
echo "  • highpass_visualization.png"
echo "  • bandpass_visualization.png"
echo ""
echo -e "${YELLOW}Open PNG files to view results!${NC}"
echo ""
echo ""
