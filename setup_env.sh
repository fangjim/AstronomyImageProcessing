#!/bin/bash
# Setup script to create and configure the conda environment

set -e

echo "================================================"
echo "Setting up Astronomy Processing Environment"
echo "================================================"
echo ""

ENV_NAME="astro-processing"

# Check if conda is available
if ! command -v conda &> /dev/null; then
    echo "Error: conda not found. Please install Miniconda or Anaconda first."
    exit 1
fi

# Check if environment already exists
if conda env list | grep -q "^${ENV_NAME} "; then
    echo "Environment '${ENV_NAME}' already exists."
    read -p "Do you want to remove and recreate it? (y/n) " -n 1 -r
    echo
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        echo "Removing existing environment..."
        conda env remove -n ${ENV_NAME} -y
    else
        echo "Using existing environment."
        conda activate ${ENV_NAME}
        exit 0
    fi
fi

echo "Creating conda environment from environment.yml..."
conda env create -f environment.yml

echo ""
echo "================================================"
echo "Environment created successfully!"
echo "================================================"
echo ""
echo "To activate the environment, run:"
echo "  conda activate ${ENV_NAME}"
echo ""
echo "Then you can:"
echo "  1. Build the project: ./demo.sh"
echo "  2. Run tests: cd build && ctest"
echo "  3. Process images: ./build/astro_process input.fits output.fits"
echo ""
echo "To deactivate: conda deactivate"
echo ""
