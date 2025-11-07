# Quick Demo - Simple Steps

## ⚠️ Important: GCC Version Compatibility

CUDA 12.3 requires GCC ≤ 12. If you have GCC 13+, you have two options:

### Option 1: Use conda environment with GCC 11 (Recommended for Fedora 42)

```bash
# Install GCC 11 via conda
conda install -y gxx_linux-64=11.* -c conda-forge

# Activate conda environment
conda activate base  # or your environment name

# Now run the demo
./demo.sh
```

### Option 2: Install GCC 12 from Fedora repos (if available)

```bash
sudo dnf install gcc-12 g++-12
export CC=gcc-12
export CXX=g++-12
./demo.sh
```

---

## 🚀 Run the Demo (After GCC setup)

```bash
# Simple one-command demo
./demo.sh
```

This will:
1. Build the project
2. Process the ROSAT X-ray image with 3 filters
3. Save outputs to `demo_output/` 
4. Show performance metrics

---

## 📊 View Results

```bash
# Install visualization dependencies
pip install astropy matplotlib numpy

# View comparison plots
python3 view_results.py
```

---

## Manual Demo (if script fails)

```bash
# 1. Build
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_CUDA_FLAGS="-allow-unsupported-compiler" \
    -DCMAKE_C_COMPILER=gcc-11 \
    -DCMAKE_CXX_COMPILER=g++-11
make -j$(nproc)
cd ..

# 2. Run processing
./build/astro_process rosat_pspc_rdf2_3_bk1.fits output_lowpass.fits --filter lowpass --cutoff 0.1

# 3. Check output
ls -lh output_lowpass.fits
```

---

## Expected Demo Output

```
================================================
Astronomy Image Processing Suite - Quick Demo
================================================

Input file: rosat_pspc_rdf2_3_bk1.fits (ROSAT PSPC X-ray image)

================================================
Demo 1: Lowpass Filtering (Remove High-Freq Noise)
================================================
Processing: rosat_pspc_rdf2_3_bk1.fits
Input image dimensions: 512x512
Filter type: Lowpass
Cutoff frequency: 0.100

Using GPU: NVIDIA GeForce RTX 3070 Laptop GPU
GPU Memory: 8192 MB total

Pipeline Performance:
  Stage 1: Reading FITS file............... 1.234 ms
  Stage 2: Hot pixel removal............... 0.123 ms
  Stage 3: Allocate pinned memory.......... 0.045 ms
  Stage 4: Transfer to GPU (async)......... 0.234 ms
  Stage 5: FFT forward transform........... 0.456 ms
  Stage 6: FFT-based filtering............. 0.234 ms
  Stage 7: FFT inverse & transfer back..... 0.567 ms

Total processing time: 2.893 ms
Throughput: 182.5 MB/s

Output written to: demo_output/rosat_lowpass.fits
```

---

## Troubleshooting

### Issue: "unsupported GNU version"
**Solution**: Install GCC ≤ 12 (see top of this document)

### Issue: "CUDA not found"
```bash
export PATH=/usr/local/cuda/bin:$PATH
export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH
```

### Issue: "CFITSIO not found"
```bash
sudo dnf install cfitsio-devel  # Fedora
```

---

For full documentation, see [DEMO.md](DEMO.md)
