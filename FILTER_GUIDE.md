# Filter Guide: Understanding Frequency Filters

## Quick Summary

| Filter Type | Keeps | Removes | Best For | Typical Cutoff |
|------------|-------|---------|----------|----------------|
| **Lowpass** | Low freq (smooth) | High freq (details) | Extended nebulae, backgrounds | 0.05 - 0.2 |
| **Highpass** | High freq (sharp) | Low freq (smooth) | Stars, compact objects | 0.1 - 0.3 |
| **Bandpass** | Mid freq (specific scale) | Very low & very high | Filaments, medium features | 0.08 - 0.2 |

---

## 1. Lowpass Filter (Smoothing)

### What it does:
- **Keeps**: Low spatial frequencies = large-scale, slowly-varying structures
- **Removes**: High spatial frequencies = fine details, noise, sharp edges

### Visual Effect:
The image looks **blurred** or **smoothed**, like looking through frosted glass.

### Astronomy Applications:
- 🌌 **Extended nebulae** - See diffuse emission without stars
- ☁️ **Dust clouds** - Large-scale structure
- 🌊 **Background emission** - Smooth extended sources
- 🎯 **Removing point sources** - Eliminate stars to see nebula

### Cutoff Value Meaning:
```
Cutoff = 0.05  →  Very aggressive smoothing (keep only 5% lowest frequencies)
                  Result: Very blurred, only large structures visible
                  
Cutoff = 0.1   →  Default: Moderate smoothing
                  Result: Stars removed, nebula structure visible
                  
Cutoff = 0.2   →  Gentle smoothing
                  Result: Still see some details, less aggressive
```

### Example Results (Horsehead Nebula):
- **Cutoff 0.1**: Smooth nebula structure, no stars → **0 objects detected** (intentional)
- The nebula's large-scale emission pattern is preserved
- Good for studying extended HII regions

---

## 2. Highpass Filter (Sharpening)

### What it does:
- **Keeps**: High spatial frequencies = fine details, edges, point sources
- **Removes**: Low spatial frequencies = smooth backgrounds, extended emission

### Visual Effect:
The image looks **sharpened** with enhanced edges and **background removed**.

### Astronomy Applications:
- ⭐ **Star detection** - Point sources pop out
- 🎯 **Compact objects** - QSOs, asteroids, variable stars
- 🔍 **Edge enhancement** - Filament boundaries
- 🌟 **Transient detection** - Supernovae, novae
- 📊 **Photometry** - Isolate stars from nebula background

### Cutoff Value Meaning:
```
Cutoff = 0.1   →  Gentle highpass (remove 10% lowest frequencies)
                  Result: Some background still visible
                  
Cutoff = 0.15  →  Default: Moderate highpass
                  Result: Stars clear, background mostly gone
                  
Cutoff = 0.3   →  Aggressive highpass
                  Result: Only sharpest features remain, very contrasty
```

### Example Results (Horsehead Nebula):
- **Cutoff 0.15**: Clear star detection → **19 objects detected**
  - 13 Stars (compact, circular, bright)
  - 5 Galaxies (extended bright regions)
  - 1 Transient (exceptionally bright)
- Nebula background subtracted
- Ideal for astrometry and photometry

---

## 3. Bandpass Filter (Scale-Selective)

### What it does:
- **Keeps**: Middle spatial frequencies = structures of a particular size
- **Removes**: Both very low AND very high frequencies

### Visual Effect:
Shows features at a **specific spatial scale** - not too big, not too small.

### Astronomy Applications:
- 🕸️ **Filamentary structures** - ISM filaments
- 🌀 **Spiral arms** - Galaxy structure at specific scales
- 🔗 **Connecting structures** - Bridges between objects
- 📏 **Size-specific detection** - Objects in a size range
- 🎨 **Medium-scale features** - Neither stars nor large nebulae

### Cutoff Value Meaning:
The cutoff defines the **center** of the frequency band kept:
```
Cutoff = 0.08  →  Emphasizes larger medium features
                  Result: Broader structures, filaments
                  
Cutoff = 0.12  →  Default: Balanced medium scale
                  Result: Mix of compact regions and filaments
                  
Cutoff = 0.2   →  Emphasizes smaller medium features
                  Result: More compact structures
```

### Example Results (Horsehead Nebula):
- **Cutoff 0.12**: Detects medium-scale features → **98 objects detected**
- Captures filaments and clumps
- Good for studying structure at specific scales

---

## Frequency Space Explained

### What is "Frequency"?
In images, frequency = **how fast intensity changes**:

- **Low frequency** (smooth):
  ```
  Intensity: ~~~~~~~~~~~~ (gentle waves)
  Example: Background sky, large nebulae
  ```

- **High frequency** (sharp):
  ```
  Intensity: ^^^^^^^^^^^^^ (sharp peaks)
  Example: Star edges, noise, fine details
  ```

### Cutoff Frequency Range:
- **0.0** = DC component (average value, no variation)
- **0.5** = Nyquist frequency (maximum frequency for pixel grid)
- **1.0** = Beyond Nyquist (not physically meaningful)

### How Filters Work in Fourier Space:

```
Original Image  →  FFT  →  2D Frequency Space
                            
In frequency space:
  Center = Low frequencies (DC component)
  Edges = High frequencies
  
Lowpass:  Keep center circle, zero outside
Highpass: Zero center circle, keep outside  
Bandpass: Keep ring at specific radius
  
Apply Mask  →  Inverse FFT  →  Filtered Image
```

---

## Choosing Cutoff Values

### General Guidelines:

**For Lowpass** (smaller = more blur):
- **0.05** - Extreme smoothing, only large structures
- **0.1** - Good for nebulae, remove most stars
- **0.15** - Gentle smoothing, some details remain
- **0.2** - Very gentle, preserves more structure

**For Highpass** (larger = more aggressive):
- **0.1** - Gentle, keeps some background
- **0.15** - Balanced star detection
- **0.2** - Strong enhancement, minimal background
- **0.3** - Extreme, only sharpest features

**For Bandpass** (tunes scale):
- **0.08** - Larger-scale filaments
- **0.12** - Balanced medium features
- **0.16** - Smaller-scale structures
- **0.2** - Approaching compact objects

### Image-Specific Tuning:

**Crowded star field** (M13, globular cluster):
- Highpass: 0.2 (aggressive to separate stars)
- Bandpass: 0.15 (medium stars)

**Diffuse nebula** (M42, Orion):
- Lowpass: 0.08 (very smooth for emission)
- Bandpass: 0.1 (filament detection)

**Galaxy** (M31, Andromeda):
- Highpass: 0.15 (stars in galaxy)
- Bandpass: 0.12 (spiral arm structure)

**Deep sky survey** (transient search):
- Highpass: 0.2 (point source detection)
- Bandpass: 0.1 (extended transients)

---

## Using Custom Cutoffs

### Command Syntax:
```bash
./run_demo.sh <input.fits> [lowpass] [highpass] [bandpass]
```

### Examples:

**Default settings:**
```bash
./run_demo.sh demo/HorseHead.fits
# Uses: lowpass=0.1, highpass=0.15, bandpass=0.12
```

**More aggressive filtering:**
```bash
./run_demo.sh demo/HorseHead.fits 0.05 0.25 0.15
# Stronger smoothing, sharper stars, finer bandpass
```

**Detect very faint stars:**
```bash
./run_demo.sh demo/HorseHead.fits 0.1 0.1 0.08
# Gentle highpass preserves fainter objects
```

**Emphasize large structures:**
```bash
./run_demo.sh demo/HorseHead.fits 0.15 0.15 0.08
# Less smoothing, larger-scale bandpass features
```

**Only change one filter:**
```bash
./run_demo.sh demo/HorseHead.fits 0.05
# Only lowpass changed to 0.05, others use defaults
```

---

## Interpreting Visualizations

Each visualization shows **3 panels**:

### Left Panel: Original Image
- Raw FITS data (grayscale)
- Shows everything: background + objects + noise

### Middle Panel: Filtered Image
- After frequency filter applied
- **Lowpass**: Blurred/smoothed version
- **Highpass**: Sharp features, dark background
- **Bandpass**: Medium-scale features isolated

### Right Panel: Detected Objects
- Filtered image with colored bounding boxes
- **Cyan boxes** = Stars (compact, circular)
- **Green boxes** = Galaxies (extended)
- **Red boxes** = Transients (very bright, compact)

### What to Look For:

**Lowpass visualization:**
- Should show smooth nebula/background
- No sharp stars
- Diffuse emission patterns

**Highpass visualization:**
- Stars clearly visible as bright points
- Dark background (removed)
- Sharp edges enhanced
- Most stars detected here

**Bandpass visualization:**
- Medium-scale clumps and filaments
- More detections than highpass
- Shows structure at specific size scale

---

## Technical Details

### Filter Implementation:
1. Read FITS image → float array
2. Apply FFT (cuFFT on GPU)
3. Generate frequency mask:
   - **Lowpass**: `mask[r] = (r < cutoff) ? 1.0 : 0.0`
   - **Highpass**: `mask[r] = (r > cutoff) ? 1.0 : 0.0`
   - **Bandpass**: `mask[r] = (|r - cutoff| < bandwidth) ? 1.0 : 0.0`
4. Multiply FFT coefficients by mask
5. Apply inverse FFT
6. Write filtered FITS

Where `r = sqrt(fx² + fy²) / max_freq` (normalized radius)

### Performance:
- GPU-accelerated FFT (CUDA)
- Typical processing time: 50-100 ms per filter
- 891×893 Horsehead image: ~70ms/filter on RTX 3070

### Thresholds:
Different filters use different detection thresholds:
- **Lowpass**: 3.0σ (only very bright extended sources)
- **Highpass**: 5.0σ (stars above noise floor)
- **Bandpass**: 4.0σ (medium-brightness features)

---

## Quick Reference Card

```
┌─────────────────────────────────────────────────────────────┐
│  FILTER TYPE  │  EFFECT        │  DETECTS      │  CUTOFF   │
├───────────────┼────────────────┼───────────────┼───────────┤
│  Lowpass      │  Blur/smooth   │  Nebulae      │  0.1      │
│  Highpass     │  Sharpen       │  Stars        │  0.15     │
│  Bandpass     │  Scale-select  │  Filaments    │  0.12     │
└─────────────────────────────────────────────────────────────┘

Smaller cutoff → More aggressive filtering
Larger cutoff  → Less aggressive filtering

Run: ./run_demo.sh <file.fits> [LP] [HP] [BP]
```

---

## Troubleshooting

**No objects detected:**
- Try different cutoff values
- Check threshold settings
- Verify image has objects at that scale

**Too many detections:**
- Increase cutoff (less aggressive)
- Increase detection threshold
- Use different filter type

**Wrong object types:**
- Classification tuned for Horsehead data
- May need adjustment for different images
- Edit `src/feature_extractor.cpp` thresholds

**Visualizations look wrong:**
- Check FITS file is valid
- Verify image dimensions
- Try different display scaling

---

## Further Reading

- **Fourier Transform**: Converting spatial → frequency domain
- **Spatial Frequency**: Cycles per pixel
- **Window Functions**: Avoiding ringing artifacts
- **Matched Filtering**: Optimal detection theory
- **PSF Fitting**: Sub-pixel centroid accuracy
