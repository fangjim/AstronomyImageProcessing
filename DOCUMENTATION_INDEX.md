# Documentation Index

## 📖 Complete Documentation Guide

All the information you need to understand and use the astronomy image processing pipeline.

---

## 🎯 Start Here

**Never used frequency filters before?**
1. Read [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md) - Quick visual guide (10 min)
2. Run the demo: `./run_demo.sh demo/HorseHead.fits`
3. Look at the PNG outputs in `demo_output/`

**Want to understand how it works?**
1. Read [HOW_FILTERS_WORK.md](HOW_FILTERS_WORK.md) - Visual diagrams and explanations (20 min)
2. Experiment with different cutoffs
3. Compare the visualizations

**Ready to customize?**
1. Read [FILTER_GUIDE.md](FILTER_GUIDE.md) - Complete technical reference (30 min)
2. Choose optimal cutoff values for your data
3. Tune detection thresholds if needed

---

## 📚 Documentation Files

### User Guides (Non-Technical)

#### [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md)
**Purpose:** Quick reference for understanding output images  
**Target:** Users who want to interpret results  
**Length:** ~10 pages, 10 minute read

**Contains:**
- What each filter visualization shows
- How to read the 3-panel outputs
- Color coding explanation (cyan/green/red boxes)
- Quick examples with expected results
- Troubleshooting common issues

**Best for:** First-time users, anyone viewing the PNG outputs

---

#### [HOW_FILTERS_WORK.md](HOW_FILTERS_WORK.md)
**Purpose:** Visual guide with diagrams explaining filters  
**Target:** Users wanting conceptual understanding  
**Length:** ~15 pages, 20 minute read

**Contains:**
- ASCII art diagrams of spatial vs frequency domain
- Visual examples showing filter effects
- How FFT transforms work (simplified)
- Real Horsehead Nebula examples
- Interactive exploration suggestions

**Best for:** Understanding the "why" behind the processing

---

#### [USER_GUIDE.md](USER_GUIDE.md)
**Purpose:** General usage and command reference  
**Target:** All users  
**Length:** ~12 pages, 15 minute read

**Contains:**
- One-command demo instructions
- Custom cutoff examples
- How to view results
- Output file explanations
- Performance metrics
- Customization options

**Best for:** Day-to-day usage reference

---

### Technical Guides (In-Depth)

#### [FILTER_GUIDE.md](FILTER_GUIDE.md)
**Purpose:** Complete technical documentation on frequency filters  
**Target:** Advanced users, astronomers, researchers  
**Length:** ~25 pages, 30 minute read

**Contains:**
- Detailed filter theory (lowpass, highpass, bandpass)
- Frequency space mathematics
- Cutoff value selection guide
- Image-specific tuning recommendations
- Technical implementation details
- Algorithm performance metrics

**Best for:** 
- Choosing optimal parameters for your data
- Understanding filter mathematics
- Scientific research applications
- Troubleshooting detection issues

---

### Project Documentation

#### [README.md](README.md)
**Purpose:** Project overview and setup  
**Target:** Developers and users  
**Length:** ~15 pages

**Contains:**
- Quick start instructions
- Team information
- System architecture
- Build instructions
- API reference
- Testing documentation
- Performance benchmarks

**Best for:** Initial setup, development reference

---

#### [demo_output/README.md](demo_output/README.md)
**Purpose:** Explanation of output files  
**Target:** Users examining results  
**Length:** ~3 pages

**Contains:**
- FITS file descriptions
- Feature catalog format
- Visualization panel explanations
- Viewing instructions

**Best for:** Understanding the `demo_output/` directory

---

## 🗺️ Learning Path

### Path 1: Quick User (Just want to process images)
```
1. README.md (Quick Start section only) - 2 min
2. Run: ./run_demo.sh demo/HorseHead.fits
3. VISUALIZATION_EXPLAINED.md - 10 min
4. Experiment with different images
```
**Time:** 15 minutes to productive use

---

### Path 2: Understanding User (Want to know how it works)
```
1. README.md (Quick Start + Overview) - 5 min
2. Run demo and view outputs
3. VISUALIZATION_EXPLAINED.md - 10 min
4. HOW_FILTERS_WORK.md - 20 min
5. Experiment with custom cutoffs
6. USER_GUIDE.md (Customization section) - 10 min
```
**Time:** 45 minutes to full understanding

---

### Path 3: Advanced User (Need to optimize for specific data)
```
1. README.md (full) - 15 min
2. Run demo and analyze results
3. HOW_FILTERS_WORK.md - 20 min
4. FILTER_GUIDE.md - 30 min
5. Experiment with various cutoffs and thresholds
6. Analyze feature catalogs
7. Modify classification thresholds if needed
```
**Time:** 2 hours to expert use

---

### Path 4: Developer (Contributing to the project)
```
1. README.md (full, including build/test sections) - 20 min
2. Review code structure
3. FILTER_GUIDE.md (Technical Details section) - 15 min
4. Run tests: ./run_tests.sh
5. Study src/ directory
6. Make modifications
```
**Time:** Ongoing

---

## 📊 Quick Reference Tables

### Filter Comparison

| Filter | Visual Effect | Detects | Default Cutoff | Adjust For |
|--------|--------------|---------|----------------|------------|
| **Lowpass** | Blur/smooth | Nebulae, diffuse emission | 0.1 | Smaller = smoother |
| **Highpass** | Sharpen | Stars, point sources | 0.15 | Larger = sharper |
| **Bandpass** | Scale-select | Filaments, medium features | 0.12 | Tunes size scale |

### Cutoff Value Guide

| Value | Lowpass | Highpass | Bandpass |
|-------|---------|----------|----------|
| **0.05** | Very smooth | - | Large structures |
| **0.08** | Strong blur | - | Larger filaments |
| **0.1** | **Default** | Gentle sharp | Medium-large |
| **0.12** | Moderate | - | **Default** medium |
| **0.15** | Gentle | **Default** balanced | Medium-small |
| **0.2** | Very gentle | Strong sharp | Small structures |
| **0.25** | - | Very sharp | - |
| **0.3** | - | Extreme | - |

### Document Cross-Reference

| Topic | Primary Doc | Secondary Doc |
|-------|------------|---------------|
| **What filters do** | VISUALIZATION_EXPLAINED.md | HOW_FILTERS_WORK.md |
| **How filters work** | HOW_FILTERS_WORK.md | FILTER_GUIDE.md |
| **Choosing cutoffs** | FILTER_GUIDE.md | USER_GUIDE.md |
| **Running demo** | USER_GUIDE.md | README.md |
| **Output format** | demo_output/README.md | VISUALIZATION_EXPLAINED.md |
| **Technical details** | FILTER_GUIDE.md | README.md |

---

## 🔍 Find Information By Topic

### "I want to understand what lowpass/highpass/bandpass means"
→ [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md) (Quick summary section)  
→ [HOW_FILTERS_WORK.md](HOW_FILTERS_WORK.md) (Detailed visual explanation)

### "How do I choose the right cutoff frequency?"
→ [FILTER_GUIDE.md](FILTER_GUIDE.md) (Choosing Cutoff Values section)  
→ [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md) (Quick Examples section)

### "What does the visualization show?"
→ [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md) (Visualization Layout section)  
→ [demo_output/README.md](demo_output/README.md)

### "How does FFT work?"
→ [HOW_FILTERS_WORK.md](HOW_FILTERS_WORK.md) (Spatial vs Frequency Domain section)  
→ [FILTER_GUIDE.md](FILTER_GUIDE.md) (Technical Details section)

### "What do the colored boxes mean?"
→ [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md) (Color coding explanation)  
→ [USER_GUIDE.md](USER_GUIDE.md) (What You'll See section)

### "How do I run with custom parameters?"
→ [USER_GUIDE.md](USER_GUIDE.md) (Custom Filter Cutoffs section)  
→ [FILTER_GUIDE.md](FILTER_GUIDE.md) (Using Custom Cutoffs section)

### "Why aren't objects being detected?"
→ [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md) (Need Help? section)  
→ [FILTER_GUIDE.md](FILTER_GUIDE.md) (Troubleshooting section)

### "What are stars vs galaxies vs transients?"
→ [USER_GUIDE.md](USER_GUIDE.md) (Object Classification section)  
→ [FILTER_GUIDE.md](FILTER_GUIDE.md) (Classification Algorithm section)

### "How fast is the processing?"
→ [USER_GUIDE.md](USER_GUIDE.md) (Performance section)  
→ [README.md](README.md) (Performance Metrics section)

---

## 💡 Tips for Effective Use

1. **Start simple:** Run with defaults first, then experiment
2. **Compare outputs:** Run same image with different cutoffs
3. **Visualize first:** Look at PNGs before analyzing catalogs
4. **Read catalogs:** Feature files contain detailed measurements
5. **Iterate:** Adjust cutoffs based on what you see
6. **Document:** Note which settings work best for your data

---

## �� Educational Use

**For students learning image processing:**
1. Start with [HOW_FILTERS_WORK.md](HOW_FILTERS_WORK.md)
2. Run demos with various cutoffs
3. Compare frequency domain representations
4. Read [FILTER_GUIDE.md](FILTER_GUIDE.md) for theory

**For astronomy students:**
1. Start with [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md)
2. Process actual astronomical data
3. Learn object classification
4. Read [FILTER_GUIDE.md](FILTER_GUIDE.md) for applications

**For programming students:**
1. Start with [README.md](README.md)
2. Review code architecture
3. Understand CUDA implementation
4. Contribute improvements

---

## 📞 Getting Help

**Issue:** Don't understand filter terminology  
**Solution:** Read [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md) first

**Issue:** Not sure what cutoff to use  
**Solution:** Check [FILTER_GUIDE.md](FILTER_GUIDE.md) "Choosing Cutoff Values" section

**Issue:** Visualizations look wrong  
**Solution:** See troubleshooting in [VISUALIZATION_EXPLAINED.md](VISUALIZATION_EXPLAINED.md)

**Issue:** Want to modify detection algorithm  
**Solution:** See [README.md](README.md) development section + [FILTER_GUIDE.md](FILTER_GUIDE.md) technical details

**Issue:** Build/compilation problems  
**Solution:** See [README.md](README.md) build instructions

---

## 🔄 Document Update History

**v3.0** (Current)
- Added VISUALIZATION_EXPLAINED.md
- Added HOW_FILTERS_WORK.md
- Added FILTER_GUIDE.md
- Added DOCUMENTATION_INDEX.md (this file)
- Updated USER_GUIDE.md with cutoff customization
- Updated README.md with documentation links

**v2.0**
- Added USER_GUIDE.md
- Added demo_output/README.md
- Enhanced README.md

**v1.0**
- Initial README.md

---

## Summary

**Total documentation:** 7 files, ~80 pages  
**Estimated reading time (all docs):** 2-3 hours  
**Quick start time:** 15 minutes  
**Time to expert use:** 2 hours

**The documentation is structured for progressive learning:**
- Start simple (visualizations)
- Understand concepts (how it works)
- Master details (filter guide)
- Customize (user guide)
- Develop (README)

Happy processing! 🌟
