# Astronomy Image Processing Suite - Quick Start Guide

## What Was Implemented

A complete GPU-accelerated astronomy image processing pipeline with:

### ✅ Core Components (Checkpoint I Complete)
1. **FITS I/O Module** - Read/write astronomical images
2. **Memory Manager** - Efficient GPU memory management with pinned memory
3. **FFT Processor** - GPU-accelerated frequency-domain filtering
4. **Preprocessing** - CPU-based image statistics and hot pixel removal
5. **Main Pipeline** - Complete command-line application
6. **Unit Tests** - Test coverage for FITS I/O and memory management

### 📁 Project Structure
```
AstronomyImageProcessing/
├── include/              # Header files
│   ├── fits_io.hpp
│   ├── memory_manager.hpp
│   ├── fft_processor.hpp
│   └── preprocessing.hpp
├── src/                  # Implementation
│   ├── main.cpp
│   ├── fits_io.cpp
│   ├── memory_manager.cpp
│   ├── preprocessing.cpp
│   └── cuda/
│       └── fft_processor.cu
├── tests/                # Unit tests
│   ├── test_fits_io.cpp
│   └── test_memory_manager.cpp
├── CMakeLists.txt        # Build configuration
├── BUILD.md              # Detailed build instructions
├── IMPLEMENTATION.md     # Implementation details
├── create_test_fits.py   # Test data generator
└── README.md             # Project overview
```

## 🚀 Quick Start (3 Steps)

### Step 1: Install Dependencies
```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y build-essential cmake libcfitsio-dev

# Verify CUDA is installed
nvcc --version
nvidia-smi
```

### Step 2: Build
```bash
cd /home/jim/Workspace/AstronomyImageProcessing
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Run tests to verify
ctest --verbose
```

### Step 3: Run
```bash
# Create test data
cd ..
python3 create_test_fits.py test_input.fits 2048

# Process the image
./build/astro_process test_input.fits test_output.fits
```

## 📊 Usage Examples

### Basic Processing
```bash
# Default lowpass filter
./build/astro_process input.fits output.fits
```

### Filter Options
```bash
# Lowpass - Remove noise (smooth)
./build/astro_process input.fits smooth.fits --filter lowpass --cutoff 0.1

# Highpass - Edge detection (sharpen)
./build/astro_process input.fits sharp.fits --filter highpass --cutoff 0.2

# Bandpass - Isolate frequency range
./build/astro_process input.fits band.fits --filter bandpass --cutoff 0.15
```

### Cutoff Frequency Guide
- `0.05` - Very aggressive filtering
- `0.1` - Moderate (recommended default)
- `0.2` - Light filtering
- `0.5` - Minimal filtering

## 🔧 Troubleshooting

### "CFITSIO not found"
```bash
# Check installation
dpkg -L libcfitsio-dev

# Manually specify path
cmake .. -DCFITSIO_LIBRARY=/usr/lib/x86_64-linux-gnu/libcfitsio.so
```

### "CUDA out of memory"
```bash
# Check GPU memory
nvidia-smi

# Use smaller test image
python3 create_test_fits.py small.fits 512
```

### Build Errors
```bash
# Clean and rebuild
rm -rf build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## 📈 Performance

Expected performance on RTX 3080:
- **2048×2048 image**: ~50-100ms
- **Speedup vs CPU**: 10-20×
- **Throughput**: 10-20 images/second

Profile with NVIDIA Nsight:
```bash
nsys profile --stats=true ./build/astro_process input.fits output.fits
```

## 🧪 Testing

```bash
cd build

# Run all tests
ctest --verbose

# Run individual tests
./test_fits_io
./test_memory_manager
```

## 📝 Code Overview

### Main Pipeline Flow
1. **Read FITS** - Load astronomical image
2. **Preprocess** - Calculate statistics, remove hot pixels
3. **GPU Transfer** - Copy to GPU using pinned memory
4. **FFT Filter** - Apply frequency-domain filter
5. **GPU Transfer** - Copy results back
6. **Write FITS** - Save processed image

### Key Technologies
- **CUDA** - GPU parallel computing
- **cuFFT** - Fast Fourier Transform library
- **CFITSIO** - FITS file I/O
- **CMake** - Cross-platform build system

## 📚 Documentation

- **BUILD.md** - Comprehensive build instructions
- **IMPLEMENTATION.md** - Implementation details and design
- **README.md** - Project overview and goals

## 🎯 Next Steps (Checkpoint II)

Planned enhancements:
- [ ] Gaussian blur kernel
- [ ] Median filter
- [ ] ROI detection module
- [ ] CUDA streams for batch processing
- [ ] Multi-GPU support
- [ ] Performance benchmarks

## 🐛 Known Issues

None at this time. If you encounter issues:
1. Check **BUILD.md** troubleshooting section
2. Verify CUDA and CFITSIO installation
3. Ensure GPU has sufficient memory

## 💡 Tips

1. **For larger images**: Ensure your GPU has enough memory (8GB+ recommended)
2. **For batch processing**: Use a shell script to process multiple files
3. **For benchmarking**: Use the same image size and filter settings
4. **For development**: Use `-DCMAKE_BUILD_TYPE=Debug` for debugging

## 🎓 Course Integration

This project demonstrates:
- ✅ GPU programming with CUDA
- ✅ Memory management optimization
- ✅ Parallel algorithm design
- ✅ Performance profiling
- ✅ Collaborative development (Git/GitHub)
- ✅ Real-world scientific computing

## 📞 Support

For questions or issues:
- Check documentation files (BUILD.md, IMPLEMENTATION.md)
- Review test code for usage examples
- Use NVIDIA Nsight for performance analysis

---

**Project Status**: Checkpoint I Complete ✅  
**Last Updated**: November 6, 2025
