#!/usr/bin/env python3
"""
Simple FITS image viewer
Usage: python view_fits.py <file.fits>
"""

import sys
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from astropy.io import fits
import numpy as np

if len(sys.argv) < 2:
    print("Usage: python view_fits.py <file.fits>")
    sys.exit(1)

filename = sys.argv[1]
print(f"Loading {filename}...")

with fits.open(filename) as hdul:
    data = hdul[0].data
    header = hdul[0].header

print(f"Image size: {data.shape}")
print(f"Data range: {data.min():.4f} to {data.max():.4f}")
print(f"Mean: {data.mean():.4f}, Std: {data.std():.4f}")

# Display
plt.figure(figsize=(10, 10))
vmin, vmax = np.percentile(data, [1, 99])
plt.imshow(data, cmap='viridis', origin='lower', vmin=vmin, vmax=vmax)
plt.colorbar(label='Intensity')
plt.title(filename)
plt.xlabel('X (pixels)')
plt.ylabel('Y (pixels)')

output = filename.replace('.fits', '_preview.png')
plt.savefig(output, dpi=150, bbox_inches='tight')
print(f"Saved: {output}")
