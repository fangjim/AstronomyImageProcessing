# How Frequency Filters Work - Visual Guide

## The Big Picture

```
┌─────────────┐         ┌──────────────┐         ┌─────────────┐
│   Original  │   FFT   │  Frequency   │  IFFT   │  Filtered   │
│    Image    │  ──────>│    Space     │  ──────>│    Image    │
│  (spatial)  │         │ (frequencies)│         │  (spatial)  │
└─────────────┘         └──────────────┘         └─────────────┘
                              │
                              │ Apply filter mask
                              ▼
                        ┌──────────────┐
                        │   LOWPASS    │ Keep center, zero edges
                        │   HIGHPASS   │ Zero center, keep edges
                        │   BANDPASS   │ Keep ring, zero rest
                        └──────────────┘
```

## Spatial vs Frequency Domain

### Spatial Domain (What You See)
```
Image = Grid of pixels with brightness values

  x →
y ┌─────────────────┐
↓ │  ·   ★   ·   ·  │  · = background
  │  ·   ·   ·   ·  │  ★ = star
  │  ·   ·   ★   ·  │
  │  ·   ·   ·   ·  │
  └─────────────────┘

Each pixel has (x, y, brightness)
```

### Frequency Domain (After FFT)
```
Same image represented as sum of sine waves

  fx →
fy┌─────────────────┐
↓ │     ╔═══╗       │  Center = DC (average)
  │     ║ ● ║       │  Near center = low freq
  │     ╚═══╝       │  Far from center = high freq
  │                 │  ● = brightest = low frequencies
  └─────────────────┘

Each point has (fx, fy, amplitude)
```

## How Each Filter Works

### LOWPASS FILTER - Keep Smooth, Remove Details

**Frequency Space Mask:**
```
   Before filtering:        Apply lowpass:         After filtering:
   
   ┌───────────┐           ┌───────────┐           ┌───────────┐
   │ ·  ·  ·  ·│           │ 0  0  0  0│           │ 0  0  0  0│
   │ ·  ███  · │           │ 0 ███  0 │           │ 0 ███  0 │
   │ · █████ · │     ×     │ 0█████ 0 │     =     │ 0█████ 0 │
   │ ·  ███  · │           │ 0 ███  0 │           │ 0 ███  0 │
   │ ·  ·  ·  ·│           │ 0  0  0  0│           │ 0  0  0  0│
   └───────────┘           └───────────┘           └───────────┘
   
   Full spectrum          Keep only center         Low freq only
                          (circle radius = cutoff)
```

**Back to Spatial Domain:**
```
   Original image:          Lowpass filtered:
   
       ★                         ◯
      ★ ★           →           ◯◯◯
       ★                         ◯
   
   Sharp star                 Blurred blob
```

**Visual Effect:** Image looks out of focus, stars blur into nebula

---

### HIGHPASS FILTER - Keep Details, Remove Smooth

**Frequency Space Mask:**
```
   Before filtering:        Apply highpass:        After filtering:
   
   ┌───────────┐           ┌───────────┐           ┌───────────┐
   │ ·  ·  ·  ·│           │ █  █  █  █│           │ ·  ·  ·  ·│
   │ ·  ███  · │           │ █ 000  █ │           │ ·  000  · │
   │ · █████ · │     ×     │ █00000 █ │     =     │ · 00000 · │
   │ ·  ███  · │           │ █ 000  █ │           │ ·  000  · │
   │ ·  ·  ·  ·│           │ █  █  █  █│           │ ·  ·  ·  ·│
   └───────────┘           └───────────┘           └───────────┘
   
   Full spectrum          Zero center circle       High freq only
                          (circle radius = cutoff)
```

**Back to Spatial Domain:**
```
   Original image:          Highpass filtered:
   
   ~~~~~~~~~~~~                  ____
   ~~~~★~~~★~~~        →          ★  ★
   ~~~~~~~~~~~~                  ‾‾‾‾
   
   Stars + nebula            Stars, no nebula
```

**Visual Effect:** Stars sharp, background removed (dark)

---

### BANDPASS FILTER - Keep Medium Scale Only

**Frequency Space Mask:**
```
   Before filtering:        Apply bandpass:        After filtering:
   
   ┌───────────┐           ┌───────────┐           ┌───────────┐
   │ ·  ·  ·  ·│           │ 0  █  █  0│           │ 0  ·  ·  0│
   │ ·  ███  · │           │ █ ███  █ │           │ · ███  · │
   │ · █████ · │     ×     │ ██000█ █ │     =     │ · ·000· · │
   │ ·  ███  · │           │ █ ███  █ │           │ · ███  · │
   │ ·  ·  ·  ·│           │ 0  █  █  0│           │ 0  ·  ·  0│
   └───────────┘           └───────────┘           └───────────┘
   
   Full spectrum          Keep only ring           Medium freq only
                          (ring at cutoff freq)
```

**Back to Spatial Domain:**
```
   Original image:          Bandpass filtered:
   
   ~~~~~~~~~~~~~~~~              ________
   ~~★-<filament>-★~~    →       - <fil> -
   ~~~~~~~~~~~~~~~~              ‾‾‾‾‾‾‾‾
   
   All features              Filament enhanced
                            (stars + nebula dimmed)
```

**Visual Effect:** Shows structures at specific scale, both larger and smaller features dimmed

---

## Cutoff Frequency Visualization

```
Frequency space (2D):

      fy
      ↑
      │       High frequency
      │     (sharp features)
      │    
      │    ┌─────────────┐
      │    │ · · · · · · │
      │    │ · · ╔═╗ · · │
      │    │ · ╔═╬═╗═╗ · │
─────┼────┼─╔═╬═╬═╬═╗═╗─┼──→ fx
      │    │ · ╚═╬═╝═╝ · │
      │    │ · · ╚═╝ · · │
      │    │ · · · · · · │
      │    └─────────────┘
      │
      │   Low frequency
      │   (smooth features)
      │
      
 Center (0,0) = DC component (average brightness)
 
 Distance from center = frequency
   r = √(fx² + fy²)
   
 Cutoff = 0.1 means:
   Keep/remove within circle of radius 0.1 × max_frequency
```

## Filter Frequency Response

```
Amplitude
   1.0 │                 
       │   LOWPASS                HIGHPASS              BANDPASS
       │    ████                      ████                ████
       │    ████                      ████              ██    ██
       │    ████                      ████            ██        ██
       │    ████                      ████          ██            ██
   0.0 │____████________________██████__________██████████████████
       0    ^                    ^                ^
          cutoff              cutoff            cutoff
       
       Keep low freq        Keep high freq     Keep mid freq
       Zero high freq       Zero low freq      Zero low & high
```

## Real Example: Horsehead Nebula

### Original Image Features:
```
┌─────────────────────────────────┐
│   ▓▓▓▓▓▓                        │  ▓ = Dense nebula
│   ▓▓▓▓▓▓     ★                  │  ░ = Diffuse emission
│   ▓▓▓▓▓▓  ░░░░░                 │  ★ = Stars
│   ▓▓▓▓▓▓  ░░★░░  ★              │  - = Filaments
│     ░░░░░-─-─-─                 │
│       ★  ░░░░                   │
└─────────────────────────────────┘
```

### After LOWPASS (cutoff 0.1):
```
┌─────────────────────────────────┐
│   ▓▓▓▓▓▓                        │  Stars gone
│   ▓▓▓▓▓▓                        │  Filaments blurred
│   ▓▓▓▓▓▓  ░░░░░                 │  Only smooth nebula
│   ▓▓▓▓▓▓  ░░░░░                 │  Good for ISM structure
│     ░░░░░░░░░░                  │
│          ░░░░                   │  → 0 objects detected
└─────────────────────────────────┘
```

### After HIGHPASS (cutoff 0.15):
```
┌─────────────────────────────────┐
│                                 │  Nebula gone
│            ★                    │  Stars bright
│               ·                 │  Clean background
│            ·      ★             │  Point sources clear
│                                 │
│       ★                         │  → 19 objects detected
└─────────────────────────────────┘  (13 stars, 5 galaxies, 1 transient)
```

### After BANDPASS (cutoff 0.12):
```
┌─────────────────────────────────┐
│   ····                          │  Nebula dimmed
│   ····       ·                  │  Stars dimmed
│   ····    -─-─                  │  Filaments enhanced
│   ····    ·─-·    ·             │  Medium structures clear
│      ··--─-─-─-                 │
│       ·   ···                   │  → 98 objects detected
└─────────────────────────────────┘  (filaments + clumps)
```

## Choosing Cutoff Values

### Effect of Changing Cutoff:

**LOWPASS:**
```
Cutoff 0.05:  ████_________  Very smooth (5% freq kept)
Cutoff 0.1 :  ██████_______  Moderate (10% freq kept)
Cutoff 0.2 :  ████████████_  Gentle (20% freq kept)
              Low ────→ High frequency
```

**HIGHPASS:**
```
Cutoff 0.1 :  _______███████  Gentle (keep 90% freq)
Cutoff 0.15:  __________████  Moderate (keep 85% freq)
Cutoff 0.3 :  _____________█  Aggressive (keep 70% freq)
              Low ────→ High frequency
```

**BANDPASS:**
```
Cutoff 0.08:    ████_______  Larger structures
Cutoff 0.12:    ____████___  Medium structures
Cutoff 0.16:    ________███  Smaller structures
                Low ────→ High frequency
                  (peak of bandpass moves)
```

## Mathematical Details

### 2D FFT Formula:
```
F(fx, fy) = ∫∫ f(x,y) × e^(-2πi(fx×x + fy×y)) dx dy

Where:
  f(x,y)    = image in spatial domain
  F(fx,fy)  = image in frequency domain
  fx, fy    = frequency coordinates
  x, y      = spatial coordinates
```

### Filter Masks:
```
Lowpass:  M(fx,fy) = { 1  if √(fx² + fy²) < cutoff
                     { 0  otherwise

Highpass: M(fx,fy) = { 0  if √(fx² + fy²) < cutoff
                     { 1  otherwise

Bandpass: M(fx,fy) = { 1  if |√(fx² + fy²) - cutoff| < bandwidth
                     { 0  otherwise
```

### Filtered Result:
```
F_filtered(fx, fy) = F(fx, fy) × M(fx, fy)

Then apply inverse FFT:
f_filtered(x,y) = IFFT[ F_filtered(fx, fy) ]
```

## Summary

| Property | Lowpass | Highpass | Bandpass |
|----------|---------|----------|----------|
| **Keeps** | Low freq | High freq | Mid freq |
| **Removes** | High freq | Low freq | Low + High |
| **Visual** | Blurred | Sharp | Scale-specific |
| **Detects** | Nebulae | Stars | Filaments |
| **Cutoff meaning** | Max freq kept | Min freq kept | Center freq |
| **Smaller cutoff** | More blur | Less sharp | Larger scale |
| **Larger cutoff** | Less blur | More sharp | Smaller scale |

## Interactive Exploration

Try different cutoffs and see results:

```bash
# Very smooth lowpass
./run_demo.sh demo/HorseHead.fits 0.05 0.15 0.12

# Aggressive highpass
./run_demo.sh demo/HorseHead.fits 0.1 0.25 0.12

# Large-scale bandpass
./run_demo.sh demo/HorseHead.fits 0.1 0.15 0.08

# All aggressive
./run_demo.sh demo/HorseHead.fits 0.05 0.25 0.08

# All gentle
./run_demo.sh demo/HorseHead.fits 0.2 0.1 0.16
```

Compare the visualizations to understand how cutoffs affect results!
