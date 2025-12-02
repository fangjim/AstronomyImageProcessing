#!/usr/bin/env python3
"""
Visualize astronomy image processing results
Shows original image, filtered output, and detected features/ROIs
"""

import numpy as np
import matplotlib.pyplot as plt
from matplotlib.patches import Rectangle
from astropy.io import fits
import sys
import os

def load_fits(filename):
    """Load FITS file and return image data"""
    with fits.open(filename) as hdul:
        data = hdul[0].data
        header = hdul[0].header
    return data, header

def load_features(filename):
    """Load feature catalog"""
    if not os.path.exists(filename):
        return None
    
    # Skip comment lines and load data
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

def classify_type(type_id):
    """Convert feature type ID to string"""
    types = {0: 'Star', 1: 'Galaxy', 2: 'Transient', 3: 'Artifact', 4: 'Unknown'}
    return types.get(type_id, 'Unknown')

def visualize_results(input_file, output_file, catalog_file='features.txt'):
    """Create visualization of processing results"""
    
    # Load images
    print(f"Loading {input_file}...")
    input_data, input_header = load_fits(input_file)
    
    print(f"Loading {output_file}...")
    output_data, output_header = load_fits(output_file)
    
    # Load features
    print(f"Loading {catalog_file}...")
    features = load_features(catalog_file)
    
    # Create figure with subplots
    if features:
        fig = plt.figure(figsize=(18, 6))
        gs = fig.add_gridspec(1, 3, hspace=0.3, wspace=0.3)
        ax1 = fig.add_subplot(gs[0, 0])
        ax2 = fig.add_subplot(gs[0, 1])
        ax3 = fig.add_subplot(gs[0, 2])
    else:
        fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 6))
    
    # Calculate display range (use percentiles to handle outliers)
    vmin_input = np.percentile(input_data, 1)
    vmax_input = np.percentile(input_data, 99)
    vmin_output = np.percentile(output_data, 1)
    vmax_output = np.percentile(output_data, 99)
    
    # Plot original image
    im1 = ax1.imshow(input_data, cmap='viridis', origin='lower', 
                     vmin=vmin_input, vmax=vmax_input)
    ax1.set_title(f'Original Image\n{os.path.basename(input_file)}', fontsize=12)
    ax1.set_xlabel('X (pixels)')
    ax1.set_ylabel('Y (pixels)')
    plt.colorbar(im1, ax=ax1, label='Intensity')
    
    # Add image info
    info_text = f"Size: {input_data.shape[1]}×{input_data.shape[0]}\n"
    info_text += f"Mean: {np.mean(input_data):.4f}\n"
    info_text += f"Std: {np.std(input_data):.4f}"
    ax1.text(0.02, 0.98, info_text, transform=ax1.transAxes,
             fontsize=9, verticalalignment='top',
             bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.8))
    
    # Plot filtered output
    im2 = ax2.imshow(output_data, cmap='viridis', origin='lower',
                     vmin=vmin_output, vmax=vmax_output)
    ax2.set_title(f'Filtered Output\n{os.path.basename(output_file)}', fontsize=12)
    ax2.set_xlabel('X (pixels)')
    ax2.set_ylabel('Y (pixels)')
    plt.colorbar(im2, ax=ax2, label='Intensity')
    
    # Plot features if available
    if features:
        im3 = ax3.imshow(output_data, cmap='gray', origin='lower',
                         vmin=vmin_output, vmax=vmax_output)
        ax3.set_title(f'Detected Features ({len(features)} total)', fontsize=12)
        ax3.set_xlabel('X (pixels)')
        ax3.set_ylabel('Y (pixels)')
        
        # Color map for feature types
        type_colors = {0: 'cyan', 1: 'yellow', 2: 'red', 3: 'gray', 4: 'white'}
        
        # Plot each feature
        for feat in features:
            # Get ROI bounding box (approximate from major/minor axes)
            box_size = max(feat['major_axis'], feat['minor_axis']) * 2
            x = feat['centroid_x'] - box_size / 2
            y = feat['centroid_y'] - box_size / 2
            
            color = type_colors.get(feat['type'], 'white')
            
            # Draw rectangle
            rect = Rectangle((x, y), box_size, box_size,
                           linewidth=1.5, edgecolor=color, facecolor='none',
                           alpha=0.7)
            ax3.add_patch(rect)
            
            # Mark centroid
            ax3.plot(feat['centroid_x'], feat['centroid_y'], '+',
                    color=color, markersize=8, markeredgewidth=1.5)
        
        # Create legend
        from matplotlib.patches import Patch
        legend_elements = [
            Patch(facecolor='cyan', edgecolor='cyan', label='Star'),
            Patch(facecolor='yellow', edgecolor='yellow', label='Galaxy'),
            Patch(facecolor='red', edgecolor='red', label='Transient'),
            Patch(facecolor='gray', edgecolor='gray', label='Artifact'),
            Patch(facecolor='white', edgecolor='white', label='Unknown')
        ]
        ax3.legend(handles=legend_elements, loc='upper right', fontsize=8)
        
        plt.colorbar(im3, ax=ax3, label='Intensity')
        
        # Print feature summary
        print(f"\n=== Feature Summary ===")
        print(f"Total features detected: {len(features)}")
        type_counts = {}
        for feat in features:
            type_name = classify_type(feat['type'])
            type_counts[type_name] = type_counts.get(type_name, 0) + 1
        
        for type_name, count in sorted(type_counts.items()):
            print(f"  {type_name}: {count}")
        
        print(f"\nTop 5 brightest features:")
        sorted_features = sorted(features, key=lambda f: f['peak_brightness'], reverse=True)
        for i, feat in enumerate(sorted_features[:5]):
            print(f"  {i+1}. Position: ({feat['centroid_x']:.1f}, {feat['centroid_y']:.1f}), "
                  f"SNR: {feat['snr']:.2f}, Type: {classify_type(feat['type'])}")
    
    plt.suptitle('Astronomy Image Processing Results', fontsize=14, fontweight='bold')
    plt.tight_layout()
    
    # Save figure
    output_png = output_file.replace('.fits', '_visualization.png')
    plt.savefig(output_png, dpi=150, bbox_inches='tight')
    print(f"\nVisualization saved to: {output_png}")
    
    # Show interactive plot
    plt.show()

def main():
    if len(sys.argv) < 3:
        print("Usage: python visualize.py <input.fits> <output.fits> [catalog.txt]")
        print("\nExample:")
        print("  python visualize.py demo/rosat_pspc_rdf2_3_bk1.fits demo/output.fits features.txt")
        sys.exit(1)
    
    input_file = sys.argv[1]
    output_file = sys.argv[2]
    catalog_file = sys.argv[3] if len(sys.argv) > 3 else 'features.txt'
    
    if not os.path.exists(input_file):
        print(f"Error: Input file not found: {input_file}")
        sys.exit(1)
    
    if not os.path.exists(output_file):
        print(f"Error: Output file not found: {output_file}")
        sys.exit(1)
    
    visualize_results(input_file, output_file, catalog_file)

if __name__ == '__main__':
    main()
