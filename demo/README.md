# Demo Results

This folder contains the results of running the astronomy image processing pipeline on the ROSAT X-ray image.

## Input Image

- **File**: `rosat_pspc_rdf2_3_bk1.fits`
- **Size**: 512×512 pixels
- **Instrument**: ROSAT PSPC (Position Sensitive Proportional Counter)
- **Description**: X-ray astronomy image from the ROSAT satellite

## Processing Results

### 1. Lowpass Filter + ROI Detection

**Purpose**: Smooth the image to enhance extended sources and detect bright regions

- **Output Image**: `output_lowpass.fits`
- **Visualization**: `output_lowpass_visualization.png` ⭐ **OPEN THIS TO VIEW**
- **Feature Catalog**: `features_lowpass.txt`
- **Detected Features**: 26 regions (4 galaxies, 22 unknown sources)
- **Filter**: Lowpass with cutoff frequency 0.1
- **ROI Threshold**: 3σ above background

**What to see in the visualization**:
- Left panel: Original ROSAT X-ray image
- Middle panel: Smoothed image after lowpass filtering
- Right panel: Detected features marked with colored boxes
  - Cyan boxes: Point sources (stars)
  - Yellow boxes: Extended sources (galaxies)
  - Red boxes: Transient sources
  - White boxes: Unknown/unclassified

### 2. Highpass Filter + ROI Detection

**Purpose**: Enhance fine details and point sources, suppress extended emission

- **Output Image**: `output_highpass.fits`
- **Visualization**: `output_highpass_visualization.png` ⭐ **OPEN THIS TO VIEW**
- **Feature Catalog**: `features_highpass.txt`
- **Detected Features**: 13 regions (5 transients, 8 unknown)
- **Filter**: Highpass with cutoff frequency 0.15
- **ROI Threshold**: 5σ above background

**What to see**:
- Sharpened features, better separation of point sources
- Fewer detections (more stringent threshold)
- More transient classifications (compact, bright sources)

### 3. Bandpass Filter (No ROI)

**Purpose**: Isolate features in a specific frequency range

- **Output Image**: `output_bandpass.fits`
- **Visualization**: `output_bandpass_visualization.png` ⭐ **OPEN THIS TO VIEW**
- **Filter**: Bandpass centered at cutoff frequency 0.12
- **No ROI detection** (demonstration of filtering only)

## Feature Catalog Format

The `.txt` files contain detected astronomical features with the following columns:

```
 1. X position (pixels)
 2. Y position (pixels)
 3. Centroid X (precise, sub-pixel)
 4. Centroid Y (precise, sub-pixel)
 5. Peak brightness
 6. Total flux
 7. Background flux
 8. Major axis length (pixels)
 9. Minor axis length (pixels)
10. Ellipticity (1 - minor/major)
11. Position angle (radians)
12. Signal-to-noise ratio
13. Sharpness (peak/average ratio)
14. Type (0=Star, 1=Galaxy, 2=Transient, 3=Artifact, 4=Unknown)
```

## How to View Results

### Option 1: Open PNG Files (Easiest)

Simply open any of the `*_visualization.png` files in your image viewer:

```bash
# Examples:
xdg-open demo/output_lowpass_visualization.png
eog demo/output_lowpass_visualization.png  # GNOME Image Viewer
```

### Option 2: Run Interactive Visualization

```bash
python visualize.py demo/rosat_pspc_rdf2_3_bk1.fits demo/output_lowpass.fits demo/features_lowpass.txt
```

This opens an interactive matplotlib window where you can zoom and inspect features.

### Option 3: Re-run the Demo

```bash
./run_demo.sh
```

This will:
1. Process the ROSAT image with 3 different filters
2. Detect ROIs and extract features (for lowpass and highpass)
3. Generate all visualizations automatically

## Processing Performance

Typical processing times on RTX 3070 Laptop GPU:

- **FITS I/O**: ~1-2 ms
- **CPU Preprocessing**: ~1 ms
- **GPU Transfer**: <1 ms
- **FFT Filtering (GPU)**: 2-10 ms
- **ROI Detection**: ~1 ms
- **Feature Extraction**: <1 ms
- **Total Pipeline**: ~200-300 ms

**Throughput**: ~1 Mpixels/sec (1 megapixel/second)

## Understanding the Results

### Lowpass Filtering
- Removes high-frequency noise
- Preserves large-scale structure
- Good for detecting extended sources (galaxies, nebulae)
- 26 features detected with 3σ threshold

### Highpass Filtering
- Removes low-frequency background
- Enhances point sources and edges
- Good for detecting compact objects (stars, quasars)
- 13 features detected with stricter 5σ threshold
- More transient classifications (compact bright sources)

### Classification
Features are automatically classified based on:
- **Stars**: Compact (low ellipticity), sharp (high peak/average)
- **Galaxies**: Extended (larger size), moderate ellipticity
- **Transients**: Very bright (high SNR), compact
- **Artifacts**: Low SNR, unusual shapes
- **Unknown**: Doesn't fit clear categories

## Next Steps

1. **Adjust Parameters**: Try different cutoff frequencies and thresholds
2. **Custom Processing**: Use the C++ API to build custom pipelines
3. **Batch Processing**: Process multiple FITS files
4. **Export Results**: Use feature catalogs for further analysis

## Questions?

See the main README.md for:
- Build instructions
- API documentation
- Performance tuning
- Troubleshooting
