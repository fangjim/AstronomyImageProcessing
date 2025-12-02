#!/usr/bin/env python3
"""
Quick visualization script - saves images without interactive display
"""

import numpy as np
import matplotlib
matplotlib.use('Agg')  # Non-interactive backend
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
from astropy.io import fits
import sys
import os

def load_fits(filename):
    with fits.open(filename) as hdul:
        return hdul[0].data, hdul[0].header

def load_features(filename):
    if not os.path.exists(filename):
        return None
    
    features = []
    with open(filename, 'r') as f:
        for line in f:
            if line.startswith('#') or line.strip() == '':
                continue
            values = line.split()
            if len(values) >= 14:
                features.append({
                    'x': int(values[0]),
                    'y': int(values[1]),
                    'centroid_x': float(values[2]),
                    'centroid_y': float(values[3]),
                    'peak_brightness': float(values[4]),
                    'total_flux': float(values[5]),
                    'background_flux': float(values[6]),
                    'major_axis': float(values[7]),
                    'minor_axis': float(values[8]),
                    'ellipticity': float(values[9]),
                    'position_angle': float(values[10]),
                    'snr': float(values[11]),
                    'sharpness': float(values[12]),
                    'type': int(values[13])
                })
    return features

def main():
    if len(sys.argv) < 3:
        print("Usage: python visualize_quick.py <input.fits> <output.fits> [catalog.txt]")
        sys.exit(1)
    
    input_file = sys.argv[1]
    output_file = sys.argv[2]
    catalog_file = sys.argv[3] if len(sys.argv) > 3 else 'features.txt'
    
    print(f"Loading {input_file}...")
    input_data, _ = load_fits(input_file)
    
    print(f"Loading {output_file}...")
    output_data, _ = load_fits(output_file)
    
    print(f"Loading {catalog_file}...")
    features = load_features(catalog_file)
    
    # Create figure
    if features:
        fig, (ax1, ax2, ax3) = plt.subplots(1, 3, figsize=(18, 6))
    else:
        fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 6))
    
    # Calculate display range
    vmin_input = np.percentile(input_data, 1)
    vmax_input = np.percentile(input_data, 99)
    vmin_output = np.percentile(output_data, 1)
    vmax_output = np.percentile(output_data, 99)
    
    # Original image
    im1 = ax1.imshow(input_data, cmap='viridis', origin='lower', 
                     vmin=vmin_input, vmax=vmax_input)
    ax1.set_title(f'Original Image\n{os.path.basename(input_file)}')
    ax1.set_xlabel('X (pixels)')
    ax1.set_ylabel('Y (pixels)')
    plt.colorbar(im1, ax=ax1, label='Intensity')
    
    # Filtered output
    im2 = ax2.imshow(output_data, cmap='viridis', origin='lower',
                     vmin=vmin_output, vmax=vmax_output)
    ax2.set_title(f'Filtered Output\n{os.path.basename(output_file)}')
    ax2.set_xlabel('X (pixels)')
    ax2.set_ylabel('Y (pixels)')
    plt.colorbar(im2, ax=ax2, label='Intensity')
    
    # Features
    if features:
        im3 = ax3.imshow(output_data, cmap='gray', origin='lower',
                         vmin=vmin_output, vmax=vmax_output)
        ax3.set_title(f'Detected Features ({len(features)} total)')
        ax3.set_xlabel('X (pixels)')
        ax3.set_ylabel('Y (pixels)')
        
        type_colors = {0: 'cyan', 1: 'yellow', 2: 'red', 3: 'gray', 4: 'white'}
        
        for feat in features:
            box_size = max(feat['major_axis'], feat['minor_axis']) * 2
            x = feat['centroid_x'] - box_size / 2
            y = feat['centroid_y'] - box_size / 2
            color = type_colors.get(feat['type'], 'white')
            
            rect = Rectangle((x, y), box_size, box_size,
                           linewidth=1.5, edgecolor=color, facecolor='none', alpha=0.7)
            ax3.add_patch(rect)
            ax3.plot(feat['centroid_x'], feat['centroid_y'], '+',
                    color=color, markersize=8, markeredgewidth=1.5)
        
        from matplotlib.patches import Patch
        legend = [
            Patch(facecolor='cyan', label='Star'),
            Patch(facecolor='yellow', label='Galaxy'),
            Patch(facecolor='red', label='Transient'),
        ]
        ax3.legend(handles=legend, loc='upper right')
        plt.colorbar(im3, ax=ax3, label='Intensity')
        
        print(f"\nDetected {len(features)} features")
        types = {}
        for f in features:
            t = ['Star', 'Galaxy', 'Transient', 'Artifact', 'Unknown'][f['type']]
            types[t] = types.get(t, 0) + 1
        for t, c in sorted(types.items()):
            print(f"  {t}: {c}")
    
    plt.suptitle('Astronomy Image Processing Results', fontsize=14, fontweight='bold')
    plt.tight_layout()
    
    output_png = output_file.replace('.fits', '_visualization.png')
    plt.savefig(output_png, dpi=150, bbox_inches='tight')
    print(f"\nSaved: {output_png}")

if __name__ == '__main__':
    main()
