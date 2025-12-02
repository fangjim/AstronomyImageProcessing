# Filter Visualization Quick Reference

## Summary: What Each Filter Shows

### 🔵 Lowpass Visualization (Smoothing)
**Purpose:** See large-scale structure without fine details

**What it removes:** Stars, noise, sharp edges  
**What it keeps:** Diffuse nebulae, smooth backgrounds, extended emission  
**Default cutoff:** 0.1 (keeps 10% lowest frequencies)

**Visual appearance:**
- Image looks blurred/fuzzy
- Stars disappear or become very faint
- Nebula structure is smooth and continuous
- Good for seeing ISM (interstellar medium) structure

**Example result (Horsehead):**
- 0 objects detected (intentional - threshold set high)
- Shows nebula's large-scale emission pattern
- All compact sources removed

**Typical adjustments:**
- **Smaller cutoff (0.05):** Even more smoothing → very blurred
- **Larger cutoff (0.2):** Less smoothing → some details remain

---

### 🔴 Highpass Visualization (Sharpening)
**Purpose:** Detect stars and compact objects

**What it removes:** Smooth backgrounds, extended nebulae, gradients  
**What it keeps:** Point sources (stars), sharp edges, compact objects  
**Default cutoff:** 0.15 (removes 15% lowest frequencies)

**Visual appearance:**
- Stars appear as bright points on dark background
- Nebula background is dark/removed
- High contrast between objects and background
- Best for stellar photometry

**Example result (Horsehead):**
- **19 objects detected** (with cutoff 0.15)
  - 13 Stars (compact circular objects)
  - 5 Galaxies (extended bright regions)
  - 1 Transient (exceptionally bright)
- **18 objects detected** (with cutoff 0.2 - more aggressive)
  - 12 Stars
  - 5 Galaxies
  - 1 Transient

**Typical adjustments:**
- **Smaller cutoff (0.1):** Gentler → keeps some background
- **Larger cutoff (0.25):** More aggressive → only sharpest features

**Color coding:**
- **Cyan boxes** = Stars
- **Green boxes** = Galaxies (extended sources)
- **Red boxes** = Transients (very bright, high SNR)

---

### 🟢 Bandpass Visualization (Scale-Selective)
**Purpose:** Isolate features at a specific spatial scale

**What it removes:** Very smooth AND very sharp features  
**What it keeps:** Medium-scale structures (filaments, clumps)  
**Default cutoff:** 0.12 (keeps frequencies around 12%)

**Visual appearance:**
- Shows structures of a particular size
- Filamentary patterns visible
- Neither smooth nebula nor point stars
- Good for morphology studies

**Example result (Horsehead):**
- **120 objects detected** (with cutoff 0.12)
- **98 objects detected** (with cutoff 0.1)
- Captures filaments and medium-sized clumps
- More detections than highpass (includes extended features)

**Typical adjustments:**
- **Smaller cutoff (0.08):** Larger-scale features emphasized
- **Larger cutoff (0.16):** Smaller-scale features emphasized

---

## Visualization Layout

Each PNG shows **3 panels side-by-side:**

```
┌──────────────┬──────────────┬──────────────┐
│   Original   │   Filtered   │   Detected   │
│              │              │              │
│  Raw FITS    │  After FFT   │  + Bounding  │
│  grayscale   │   filter     │    Boxes     │
└──────────────┴──────────────┴──────────────┘
```

**Panel 1 - Original:** Raw input image  
**Panel 2 - Filtered:** After frequency filter applied  
**Panel 3 - Detected:** Objects found with colored boxes

---

## Frequency Explained Simply

**Spatial Frequency** = How fast the image brightness changes

### Low Frequency Example:
```
Brightness:  ~~~~~~~~~~~~~~~~
             Gentle, smooth variation
             
Objects:     Large nebulae, backgrounds, dust clouds
```

### High Frequency Example:
```
Brightness:  ^v^v^v^v^v^v^v^
             Sharp, rapid variation
             
Objects:     Star edges, noise, fine details
```

### Cutoff Value:
- Number between **0.0** and **0.5**
- **Lower = more aggressive** filtering
- **Higher = less aggressive** filtering

---

## Choosing the Right Filter

### Goal: Find all stars
**Use:** Highpass filter (cutoff 0.15-0.2)  
**Result:** Stars detected with high contrast

### Goal: Map nebula structure
**Use:** Lowpass filter (cutoff 0.1-0.15)  
**Result:** Smooth extended emission

### Goal: Study filaments
**Use:** Bandpass filter (cutoff 0.08-0.15)  
**Result:** Filamentary structure at specific scale

### Goal: Compare multiple scales
**Use:** All three filters with custom cutoffs  
**Command:** `./run_demo.sh image.fits 0.1 0.2 0.12`

---

## Current Default Values

These are optimized for the Horsehead Nebula image:

| Filter | Cutoff | Detection Threshold | Objects Found |
|--------|--------|-------------------|---------------|
| Lowpass | 0.1 | 3.0σ | 0 |
| Highpass | 0.15 | 5.0σ | 19 |
| Bandpass | 0.12 | 4.0σ | 98 |

**σ = standard deviation** (statistical significance)

---

## Quick Examples

### Aggressive star detection:
```bash
./run_demo.sh demo/HorseHead.fits 0.1 0.25 0.15
```
- Highpass cutoff 0.25 → very sharp
- Result: Only brightest stars

### Emphasize large structures:
```bash
./run_demo.sh demo/HorseHead.fits 0.05 0.15 0.08
```
- Lowpass cutoff 0.05 → very smooth
- Bandpass cutoff 0.08 → larger filaments

### Balanced medium features:
```bash
./run_demo.sh demo/HorseHead.fits 0.1 0.15 0.12
```
- Default settings
- Good all-around performance

---

## Understanding the Math

### Fourier Transform:
Converts image from **spatial domain** → **frequency domain**

**Spatial domain:** Pixels arranged in x,y grid  
**Frequency domain:** Sine/cosine waves of different frequencies

Every image is a sum of waves:
```
Image = (low freq waves) + (medium freq waves) + (high freq waves)
```

**Filters select which waves to keep:**
- Lowpass: Keep only low frequency waves
- Highpass: Keep only high frequency waves
- Bandpass: Keep only medium frequency waves

After filtering, convert back: **frequency domain** → **spatial domain**

Result: Filtered image with selected features enhanced/removed

---

## See Also

- **FILTER_GUIDE.md** - Complete technical documentation
- **USER_GUIDE.md** - General usage instructions
- **demo_output/README.md** - Output file explanations
- **README.md** - Project overview

---

## Need Help?

**Not sure what cutoff to use?**
- Start with defaults: `./run_demo.sh image.fits`
- View results, then adjust

**Want more objects detected?**
- Decrease cutoff (less aggressive filtering)
- Or decrease threshold in run_demo.sh

**Want fewer false detections?**
- Increase cutoff (more aggressive filtering)
- Or increase threshold in run_demo.sh

**Image looks wrong?**
- Check FITS file is valid: `fitsinfo image.fits`
- Try different scaling in visualization
- Verify dimensions are reasonable
