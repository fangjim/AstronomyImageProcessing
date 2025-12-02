# Quick Start Guide - ROI Detection and Feature Extraction

## Prerequisites
Make sure the project is built. If not:
```bash
cd /home/jim/Workspace/AstronomyImageProcessing
export PATH=/usr/local/cuda/bin:$PATH
export CC=/home/jim/miniconda3/envs/astro-processing/bin/x86_64-conda-linux-gnu-gcc
export CXX=/home/jim/miniconda3/envs/astro-processing/bin/x86_64-conda-linux-gnu-c++
rm -rf build
cmake -B build -S . \
    -DCMAKE_CUDA_COMPILER=/usr/local/cuda/bin/nvcc \
    -DCMAKE_CUDA_HOST_COMPILER=/home/jim/miniconda3/envs/astro-processing/bin/x86_64-conda-linux-gnu-gcc
cmake --build build -j$(nproc)
```

## Basic Usage

### 1. Create a Test Image
```bash
python create_test_fits.py test_image.fits 512
```

### 2. Process Without ROI Detection
```bash
./build/astro_process test_image.fits output.fits --filter lowpass --cutoff 0.1
```

### 3. Process With ROI Detection and Feature Extraction
```bash
./build/astro_process test_image.fits output_with_roi.fits \
    --filter lowpass --cutoff 0.1 \
    --roi --threshold 5.0 --catalog features.txt
```

## Understanding the Output

### Console Output
```
[OPTIONAL] ROI Detection and Feature Extraction...
ROI Selector initialized for 512x512 images
  Image mean: 6.33771, stddev: 27.6046
  Detecting regions brighter than 144.361 (mean + 5*sigma)
  Found 13 bright regions
  Detected 13 regions of interest
Feature Extractor initialized for 512x512 images
Extracting features from 13 ROIs...
Extracted 13 features
Exported 13 features to features.txt
  Time: 1 ms
```

### Feature Catalog (features.txt)
Each line contains 14 space-separated values:
1. **X**: X position in pixels
2. **Y**: Y position in pixels
3. **Centroid X**: Precise X centroid (sub-pixel)
4. **Centroid Y**: Precise Y centroid (sub-pixel)
5. **Peak Brightness**: Maximum pixel value
6. **Total Flux**: Sum of all pixels (background-subtracted)
7. **Background Flux**: Estimated local background
8. **Major Axis**: Length in pixels
9. **Minor Axis**: Width in pixels
10. **Ellipticity**: 1 - (minor/major), 0=circular, 1=linear
11. **Position Angle**: Orientation in radians
12. **SNR**: Signal-to-noise ratio
13. **Sharpness**: Point-source measure (higher = more star-like)
14. **Type**: 0=Star, 1=Galaxy, 2=Transient, 3=Artifact, 4=Unknown

## Adjusting Detection Parameters

### Threshold
Controls sensitivity of detection:
```bash
# Very sensitive (finds faint objects)
--threshold 3.0

# Default (good balance)
--threshold 5.0

# Conservative (only bright objects)
--threshold 10.0
```

The threshold is in units of sigma (standard deviations above the mean).

### Filter Type
Different filters work better for different science cases:

```bash
# Lowpass - good for extended sources (galaxies)
--filter lowpass --cutoff 0.1

# Highpass - good for point sources (stars)
--filter highpass --cutoff 0.2

# Bandpass - good for specific scales
--filter bandpass --cutoff 0.15
```

## Analyzing Results

### View the Catalog
```bash
# See header and first few detections
head -20 features.txt

# Count total detections
grep -v "^#" features.txt | wc -l

# Find brightest objects
grep -v "^#" features.txt | sort -k5 -rn | head -10

# Find objects with highest SNR
grep -v "^#" features.txt | sort -k12 -rn | head -10
```

### Filter by Object Type
```bash
# Stars (type=0)
grep -v "^#" features.txt | awk '$14 == 0'

# Galaxies (type=1)
grep -v "^#" features.txt | awk '$14 == 1'

# Transients (type=2)
grep -v "^#" features.txt | awk '$14 == 2'
```

### Statistics
```bash
# Average SNR
grep -v "^#" features.txt | awk '{sum+=$12; n++} END {print sum/n}'

# Average ellipticity
grep -v "^#" features.txt | awk '{sum+=$10; n++} END {print sum/n}'

# Object type distribution
grep -v "^#" features.txt | awk '{types[$14]++} END {for (t in types) print t, types[t]}'
```

## Common Workflows

### 1. Sky Survey Processing
Process large images to find all objects:
```bash
./build/astro_process survey_image.fits processed.fits \
    --filter lowpass --cutoff 0.08 \
    --roi --threshold 5.0 --catalog survey_catalog.txt
```

### 2. Transient Detection
Look for bright, compact sources:
```bash
./build/astro_process transient_search.fits output.fits \
    --filter highpass --cutoff 0.15 \
    --roi --threshold 7.0 --catalog transients.txt
```

Then filter for high SNR, compact objects:
```bash
grep -v "^#" transients.txt | awk '$12 > 10 && $8 < 5.0' > candidates.txt
```

### 3. Galaxy Morphology
Find and analyze extended sources:
```bash
./build/astro_process galaxy_field.fits output.fits \
    --filter lowpass --cutoff 0.1 \
    --roi --threshold 4.0 --catalog galaxies.txt
```

Then select extended, elliptical objects:
```bash
grep -v "^#" galaxies.txt | awk '$8 > 8.0 && $10 > 0.3' > elliptical_galaxies.txt
```

## Performance Tips

1. **Threshold Selection**: Lower threshold finds more objects but increases processing time
2. **Image Size**: Larger images take longer for ROI detection (linear in pixels)
3. **Filter Selection**: Lowpass is fastest, bandpass is slowest
4. **Batch Processing**: Process multiple images in parallel with shell scripts

## Troubleshooting

### No Objects Found
- Check threshold (try lowering it)
- Verify image has bright objects (check with visualization tool)
- Try different filter settings

### Too Many Detections
- Increase threshold
- Use highpass filter to remove extended background
- Check for image artifacts

### Classification Issues
- Classification is rule-based and approximate
- Review morphological parameters manually
- Consider implementing custom classification rules

## Next Steps

See `ROI_FEATURE_EXTRACTION.md` for:
- Detailed algorithm descriptions
- Technical implementation details
- Future enhancement ideas

See `README.md` for:
- Full project documentation
- Build instructions
- Team information
