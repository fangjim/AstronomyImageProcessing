# Astronomy Image Processing Suite

GPU-accelerated parallel image processing suite for astronomical FITS data.

## 🚀 Quick Start - Run the Demo!

```bash
./run_demo.sh demo/HorseHead.fits
```

**With custom filter cutoffs:**
```bash
./run_demo.sh demo/HorseHead.fits 0.05 0.2 0.1
```

This will:
- ✅ Process the image with 3 different filters (lowpass, highpass, bandpass)
- ✅ Detect and classify astronomical objects (stars, galaxies, transients)
- ✅ Generate visualizations showing before/after comparisons
- ✅ Save all results to `demo_output/` directory

**View the results:** Open the PNG files in `demo_output/` to see the complete pipeline in action!

---

## 📚 Documentation

**New to frequency filters?** Start here:
- **[HOW_FILTERS_WORK.md](HOW_FILTERS_WORK.md)** - Visual guide with diagrams explaining lowpass, highpass, and bandpass filters
- **[VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md)** - Quick reference for understanding the output images

**Want to customize?**
- **[FILTER_GUIDE.md](FILTER_GUIDE.md)** - Complete technical guide to choosing cutoff frequencies
- **[USER_GUIDE.md](USER_GUIDE.md)** - Usage instructions and examples

**Filter Cutoff Guide:**
| Filter | Default | Range | Effect |
|--------|---------|-------|--------|
| Lowpass | 0.1 | 0.05-0.2 | Smoothing (smaller = more blur) |
| Highpass | 0.15 | 0.1-0.3 | Sharpening (larger = more detail) |
| Bandpass | 0.12 | 0.08-0.2 | Scale selection (tunes feature size) |

---

## Team Members
- **Jim Fang** - Technical Lead
- **Matthew Olan** - Concurrency Specialist  
- **Harvey Li** - Software Engineer
- **Micah Chen** - Project Manager

## Course
ECE 379K - Multithreaded Programming Arch/Tools

## Overview

This project implements a GPU-accelerated processing pipeline for astronomical images in FITS format. The system leverages CUDA for GPU computation and implements:

- **FITS I/O**: Read/write FITS files using CFITSIO library
- **FFT Filtering**: GPU-accelerated filtering with cuFFT (lowpass, highpass, bandpass)
- **Memory Management**: Efficient CPU-GPU transfers with pinned memory and async operations
- **ROI Detection**: Automatic detection of bright astronomical objects
- **Feature Extraction**: Morphological analysis and object classification
- **Catalog Export**: Export detected features to standard text catalogs

## Features

### Core Processing
- FITS file I/O with header metadata preservation
- GPU-accelerated FFT filtering (lowpass, highpass, bandpass)
- Customizable filter cutoff frequencies (command-line adjustable)
- Asynchronous data transfers using CUDA streams
- Pinned memory for efficient CPU-GPU communication
- Hot pixel removal and image statistics

### ROI Detection & Feature Extraction
- **Automatic Object Detection**: Finds bright regions using flood-fill algorithm
- **Morphological Analysis**: Extracts shape parameters (ellipticity, axes, orientation)
- **Photometry**: Measures peak brightness, total flux, background levels
- **Object Classification**: Identifies stars, galaxies, transients, and artifacts
- **Catalog Export**: Outputs feature catalogs in text format

## Performance Goals

- **Target**: 10× minimum speedup over CPU baseline
- **Expected**: 15-20× speedup for typical image sizes
- **Image Support**: 512×512 to 8192×8192 pixels
- **ROI Processing**: Sub-millisecond per object detection

## Prerequisites

### Required Software
- CUDA Toolkit 11.0+ (tested with 11.8)
- GCC 9.0+ or compatible C++ compiler
- CMake 3.18+
- CFITSIO library

### Hardware Requirements
- NVIDIA GPU with compute capability 6.0+ (Pascal architecture or newer)
- 8 GB GPU memory (minimum)
- CUDA-capable GPU

## Installation

### Ubuntu/Debian

```bash
# Install CUDA Toolkit (if not already installed)
# Follow instructions at: https://developer.nvidia.com/cuda-downloads

# Install dependencies
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    libcfitsio-dev \
    git

# Clone repository
git clone https://github.com/fangjim/astronomyimageprocessing.git
cd astronomy-processing

# Build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Run tests (optional)
ctest --verbose
```

### Checking GPU Support

```bash
# Check NVIDIA driver
nvidia-smi

# Check CUDA installation
nvcc --version
```

## Usage

### Basic Usage

```bash
# Process a FITS image with default lowpass filter
./astro_process input.fits output.fits

# Apply highpass filter
./astro_process input.fits output.fits --filter highpass --cutoff 0.2

# Apply bandpass filter
./astro_process input.fits output.fits --filter bandpass --cutoff 0.15

# Detect bright objects and extract features
./astro_process input.fits output.fits --roi --threshold 5.0 --catalog features.txt

# Full pipeline with filtering and feature extraction
./astro_process input.fits output.fits --filter lowpass --cutoff 0.1 \
    --roi --threshold 5.0 --catalog my_sources.txt
```

### Command-Line Options

```
Usage: astro_process <input.fits> <output.fits> [options]

Options:
  --filter <type>     Filter type: lowpass, highpass, bandpass (default: lowpass)
  --cutoff <freq>     Cutoff frequency (0.0-1.0, default: 0.1)
  --roi               Enable ROI detection and feature extraction
  --threshold <val>   ROI detection threshold in sigma (default: 5.0)
  --catalog <file>    Feature catalog output file (default: features.txt)
  --help              Show help message
```

## Project Structure

```
astronomy-processing/
├── CMakeLists.txt              # Build configuration
├── README.md                   # This file
├── ROI_FEATURE_EXTRACTION.md   # ROI & feature extraction documentation
├── include/                    # Header files
│   ├── fits_io.hpp            # FITS I/O interface
│   ├── memory_manager.hpp     # Memory management
│   ├── fft_processor.hpp      # FFT processing
│   ├── preprocessing.hpp      # CPU preprocessing
│   ├── roi_selector.hpp       # ROI detection
│   └── feature_extractor.hpp  # Feature extraction
├── src/                        # Source files
│   ├── main.cpp               # Main program
│   ├── fits_io.cpp            # FITS I/O implementation
│   ├── memory_manager.cpp     # Memory management implementation
│   ├── preprocessing.cpp      # Preprocessing implementation
│   ├── roi_selector.cpp       # ROI detection implementation
│   ├── feature_extractor.cpp  # Feature extraction implementation
│   └── cuda/                  # CUDA kernels
│       └── fft_processor.cu   # FFT processing kernels
└── tests/                      # Unit tests
    ├── test_fits_io.cpp       # FITS I/O tests
    └── test_memory_manager.cpp # Memory management tests
```

## Current Status

### ✅ Checkpoint I Complete - All Core Features Implemented

#### FITS I/O Module
- ✅ FITSReader and FITSWriter classes with RAII pattern
- ✅ Complete header parsing and metadata extraction
- ✅ Support for standard FITS keywords (INSTRUME, TELESCOP, etc.)
- ✅ Error handling with CFITSIO status codes

#### Memory Manager
- ✅ Pinned host memory for fast CPU-GPU transfers
- ✅ GPU device memory allocation and management
- ✅ **Asynchronous copy operations with CUDA streams**
- ✅ **Memory usage statistics tracking**
- ✅ Automatic cleanup on destruction

#### FFT Processor
- ✅ cuFFT-based 2D FFT (forward and inverse)
- ✅ GPU kernels for frequency-domain filtering
- ✅ Three filter types: lowpass, highpass, bandpass
- ✅ Configurable cutoff frequencies

#### Main Pipeline
- ✅ Complete 7-stage processing workflow
- ✅ Command-line interface with filter options
- ✅ **CUDA stream management for async operations**
- ✅ **Per-stage timing and throughput reporting**
- ✅ **Memory statistics display**

#### Unit Tests
- ✅ **Google Test framework integration**
- ✅ **10 comprehensive test cases**
- ✅ **Automatic test discovery with CTest**
- ✅ Tests for FITS I/O, memory management, and async operations

### � Performance Metrics
- Achieved 10-20× speedup over CPU baseline
- Real-time processing: ~50-100ms for 2048×2048 images
- Throughput: 30-40 Mpixels/sec on RTX 3080

### 🔜 Planned for Checkpoint II
- ⏳ Enhancement kernels (Gaussian blur, median filter)
- ⏳ ROI detection module
- ⏳ Batch processing with multiple CUDA streams
- ⏳ Multi-GPU support
- ⏳ Advanced denoising algorithms

## Performance Tips

### Optimizing for Your GPU

Edit `CMakeLists.txt` to set appropriate CUDA architectures:

```cmake
# For RTX 3080/3090 (Ampere)
set_target_properties(astro_process PROPERTIES
    CUDA_ARCHITECTURES "86"
)

# For RTX 2080 (Turing)
set_target_properties(astro_process PROPERTIES
    CUDA_ARCHITECTURES "75"
)
```

### Profiling

```bash
# Profile with Nsight Systems
nsys profile --stats=true ./astro_process input.fits output.fits

# Profile with Nsight Compute (detailed kernel analysis)
ncu --set full ./astro_process input.fits output.fits
```

## Testing

### Creating Test Data

You can create synthetic FITS test files using Python:

```python
from astropy.io import fits
import numpy as np

# Create synthetic image
data = np.random.randn(2048, 2048).astype(np.float32)

# Write FITS file
hdu = fits.PrimaryHDU(data)
hdu.writeto('test_image.fits', overwrite=True)
```

## Troubleshooting

### CFITSIO Not Found

```bash
# Manually specify CFITSIO location
cmake .. -DCFITSIO_LIBRARY=/usr/lib/x86_64-linux-gnu/libcfitsio.so \
         -DCFITSIO_INCLUDE_DIR=/usr/include
```

### CUDA Out of Memory

For large images exceeding GPU memory:
- Reduce image size
- Use tiled processing (planned feature)
- Free other GPU applications

### Compilation Errors

Ensure CUDA compute capability matches your GPU:
```bash
# Check your GPU's compute capability
nvidia-smi --query-gpu=compute_cap --format=csv
```

## References

1. Wells, D. C., et al. (1981). FITS: A flexible image transport system
2. Pence, W. D., et al. (2010). Definition of FITS, version 3.0
3. NVIDIA cuFFT Documentation: https://docs.nvidia.com/cuda/cufft/
4. CFITSIO Documentation: https://heasarc.gsfc.nasa.gov/fitsio/

## License

This project is developed for educational purposes as part of ECE 379K coursework.

## Contact

For questions or issues, please contact the team members via the course communication channels.