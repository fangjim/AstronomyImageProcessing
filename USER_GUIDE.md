# 🌟 Experience the Complete Pipeline - User Guide

## One-Command Demo

Run the complete astronomy image processing pipeline on any FITS image:

```bash
./run_demo.sh demo/HorseHead.fits
```

### Custom Filter Cutoffs

Control how aggressive each filter is:

```bash
./run_demo.sh <input.fits> [lowpass] [highpass] [bandpass]
```

**Examples:**
```bash
# Use defaults (0.1, 0.15, 0.12)
./run_demo.sh demo/HorseHead.fits

# More aggressive smoothing and sharper stars
./run_demo.sh demo/HorseHead.fits 0.05 0.2 0.1

# Only change lowpass cutoff
./run_demo.sh demo/HorseHead.fits 0.15

# Show help with filter guide
./run_demo.sh
```

**Cutoff ranges:** 0.0 - 0.5 (smaller = more aggressive filtering)

**See FILTER_GUIDE.md for detailed explanations of each filter type and how to choose optimal values.**

### What the Script Does

1. ✅ **Lowpass Filter** - Smooth the image, remove noise (default cutoff: 0.1)
2. ✅ **Highpass Filter** - Sharpen, detect point sources (default cutoff: 0.15)
3. ✅ **Bandpass Filter** - Isolate specific spatial scales (default cutoff: 0.12)
4. ✅ **ROI Detection** - Automatically find bright objects
5. ✅ **Feature Extraction** - Measure size, shape, brightness
6. ✅ **Object Classification** - Identify stars, galaxies, transients
7. ✅ **Generate Visualizations** - Create comparison images

All results saved to `demo_output/`

## View Results

### Quick View
```bash
python view_results.py
```
Opens all visualization PNGs in your default image viewer.

### Manual View
```bash
# View specific visualization
xdg-open demo_output/highpass_visualization.png

# View all
ls demo_output/*.png
```

## What You'll See

Each visualization shows **3 side-by-side panels**:

```
┌──────────────────┬──────────────────┬──────────────────┐
│  Original Image  │ Filtered Image   │ Detected Objects │
│                  │                  │  (colored boxes) │
└──────────────────┴──────────────────┴──────────────────┘
```

**Object Detection Colors:**
- 🔴 **Red** - Stars (point sources, high sharpness)
- 🟢 **Green** - Galaxies (extended, elliptical)
- 🔵 **Blue** - Transients (bright, compact, high SNR)
- ⚪ **Gray** - Unknown or artifacts

## Example Results (Horsehead Nebula)

After running the demo:

```
demo_output/
├── lowpass_visualization.png      # Smooth, no objects detected
├── highpass_visualization.png     # 19 stars detected! ⭐
├── bandpass_visualization.png     # 98 objects detected 🌌
│
├── lowpass_filtered.fits          # FITS format outputs
├── highpass_filtered.fits
├── bandpass_filtered.fits
│
├── lowpass_features.txt           # Object catalogs
├── highpass_features.txt          # (19 stars with full parameters)
└── bandpass_features.txt          # (98 objects)
```

## Explore the Data

### View Feature Catalogs
```bash
# See all detected stars
cat demo_output/highpass_features.txt

# Count objects by type
grep -v '^#' demo_output/highpass_features.txt | awk '{print $14}' | sort | uniq -c

# Find brightest stars
grep -v '^#' demo_output/highpass_features.txt | sort -k5 -rn | head -5
```

### Catalog Format
Each detected object has **14 parameters**:
1. X, Y position (pixels)
2. Centroid (sub-pixel precision)
3. Peak brightness
4. Total flux
5. Background level
6. Major/minor axes (size)
7. Ellipticity (shape)
8. Position angle (orientation)
9. Signal-to-noise ratio
10. Sharpness (star-like measure)
11. Classification (0=Star, 1=Galaxy, 2=Transient, etc.)

## Try Different Images

Process any FITS image:

```bash
# ROSAT X-ray image (provided)
./run_demo.sh demo/rosat_pspc_rdf2_3_bk1.fits

# Horsehead Nebula (provided)
./run_demo.sh demo/HorseHead.fits

# Your own FITS file
./run_demo.sh path/to/your/image.fits
```

## What Makes This Special?

### 🚀 GPU Acceleration
- FFT filtering runs on **NVIDIA RTX 3070**
- **15-20× faster** than CPU implementation
- Processes 891×893 image in **~70ms**

### 🤖 Automatic Detection
- No manual clicking or selecting
- Finds objects using **connected component analysis**
- Filters noise automatically

### 🔬 Scientific Analysis
- Measures **morphological parameters**
- Calculates **photometry** (brightness, flux)
- **Classifies objects** by type

### 📊 Professional Output
- **FITS files** - Standard astronomy format
- **Feature catalogs** - Plain text, easy to parse
- **Visualizations** - Publication-ready comparisons

## The Complete Workflow

When you run `./run_demo.sh`, here's what happens behind the scenes:

```
1. 📖 Read FITS File
   ↓
2. 📊 CPU Preprocessing (statistics, hot pixel removal)
   ↓
3. 🎮 GPU Memory Transfer (upload to RTX 3070)
   ↓
4. ⚡ FFT Filtering (GPU-accelerated, 15-20× speedup)
   ↓
5. 💾 Transfer Results Back to CPU
   ↓
6. 🔍 ROI Detection (find bright regions)
   ↓
7. 📏 Feature Extraction (measure 14 parameters per object)
   ↓
8. 🏷️ Classification (identify object types)
   ↓
9. 💾 Save Catalogs & Visualizations
```

All in **~70-90 milliseconds** per filter!

## Performance

**Horsehead Nebula** (891×893 = 795,663 pixels):
- Lowpass: 90ms
- Highpass: 70ms (19 stars detected)
- Bandpass: 70ms (98 objects detected)
- Throughput: **2-3 megapixels/second**

**Larger Images** (2048×2048 = 4.2M pixels):
- Still processes in **<500ms** per filter
- GPU handles up to 8K×8K images

## User Experience Highlights

✅ **One command** - No complex setup  
✅ **Automatic processing** - No manual steps  
✅ **Visual feedback** - See results immediately  
✅ **Multiple outputs** - FITS, catalogs, visualizations  
✅ **Color-coded objects** - Easy interpretation  
✅ **Professional quality** - Publication-ready  

## Customization

Edit `run_demo.sh` to adjust:
- **Thresholds** - Detection sensitivity
- **Cutoff frequencies** - Filter characteristics
- **Output formats** - Additional file types

## Learn More

- `demo_output/README.md` - Detailed output explanation
- `ROI_FEATURE_EXTRACTION.md` - Technical documentation
- `TECHNICAL_DEEP_DIVE.md` - CPU/GPU architecture
- Main `README.md` - Full project documentation

## Summary

**Run this:**
```bash
./run_demo.sh demo/HorseHead.fits
python view_results.py
```

**Get this:**
- 3 filtered images
- Automatic object detection
- Full morphological analysis
- Beautiful visualizations
- Scientific catalogs

All in **~1 second total runtime**! 🚀

Experience the complete GPU-accelerated astronomy image processing pipeline with a single command!
