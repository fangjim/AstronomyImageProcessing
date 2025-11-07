#!/usr/bin/env python3
"""
Quick visualization script to compare original and processed FITS images
Requires: astropy, matplotlib, numpy
"""

import os
import sys
import numpy as np
import matplotlib.pyplot as plt
from astropy.io import fits

def plot_comparison(original_file, output_dir='demo_output'):
    """Plot original and processed FITS images side by side"""
    
    # Check if files exist
    if not os.path.exists(original_file):
        print(f"Error: {original_file} not found")
        return
    
    if not os.path.exists(output_dir):
        print(f"Error: {output_dir} directory not found. Run demo.sh first!")
        return
    
    # Load original image
    with fits.open(original_file) as hdul:
        original_data = hdul[0].data
        header = hdul[0].header
    
    # Find processed images
    processed_files = {
        'Lowpass': os.path.join(output_dir, 'rosat_lowpass.fits'),
        'Highpass': os.path.join(output_dir, 'rosat_highpass.fits'),
        'Bandpass': os.path.join(output_dir, 'rosat_bandpass.fits'),
    }
    
    # Check which files exist
    available_files = {k: v for k, v in processed_files.items() if os.path.exists(v)}
    
    if not available_files:
        print("No processed images found. Run demo.sh first!")
        return
    
    # Create figure
    n_plots = len(available_files) + 1
    fig, axes = plt.subplots(1, n_plots, figsize=(5*n_plots, 5))
    
    if n_plots == 1:
        axes = [axes]
    
    # Display settings
    vmin, vmax = np.percentile(original_data, [1, 99])
    
    # Plot original
    im = axes[0].imshow(original_data, cmap='viridis', origin='lower', 
                        vmin=vmin, vmax=vmax)
    axes[0].set_title(f'Original\n{header.get("TELESCOP", "ROSAT")} PSPC', 
                      fontsize=12, fontweight='bold')
    axes[0].axis('off')
    
    # Plot processed images
    for idx, (name, filepath) in enumerate(available_files.items(), start=1):
        with fits.open(filepath) as hdul:
            processed_data = hdul[0].data
        
        axes[idx].imshow(processed_data, cmap='viridis', origin='lower',
                        vmin=vmin, vmax=vmax)
        axes[idx].set_title(f'{name} Filtered', fontsize=12, fontweight='bold')
        axes[idx].axis('off')
    
    # Add colorbar
    fig.colorbar(im, ax=axes, orientation='horizontal', 
                 fraction=0.046, pad=0.04, label='Intensity')
    
    # Add overall title
    fig.suptitle('ROSAT PSPC X-ray Image Processing Demo', 
                 fontsize=16, fontweight='bold', y=0.98)
    
    plt.tight_layout()
    
    # Save figure
    output_path = os.path.join(output_dir, 'comparison.png')
    plt.savefig(output_path, dpi=150, bbox_inches='tight')
    print(f"✓ Saved comparison plot to: {output_path}")
    
    # Show plot
    plt.show()

def print_stats(fits_file):
    """Print basic statistics about a FITS file"""
    with fits.open(fits_file) as hdul:
        data = hdul[0].data
        header = hdul[0].header
        
        print(f"\n{'='*60}")
        print(f"File: {os.path.basename(fits_file)}")
        print(f"{'='*60}")
        print(f"Telescope: {header.get('TELESCOP', 'N/A')}")
        print(f"Instrument: {header.get('INSTRUME', 'N/A')}")
        print(f"Dimensions: {data.shape}")
        print(f"Data type: {data.dtype}")
        print(f"\nStatistics:")
        print(f"  Min:    {np.min(data):.4f}")
        print(f"  Max:    {np.max(data):.4f}")
        print(f"  Mean:   {np.mean(data):.4f}")
        print(f"  Median: {np.median(data):.4f}")
        print(f"  Std:    {np.std(data):.4f}")

if __name__ == '__main__':
    print("="*60)
    print("Astronomy Image Processing - Results Viewer")
    print("="*60)
    
    # Check dependencies
    try:
        import astropy
        import matplotlib
    except ImportError as e:
        print(f"Error: Missing dependency - {e}")
        print("\nInstall with: pip install astropy matplotlib")
        sys.exit(1)
    
    # Input file
    original = 'rosat_pspc_rdf2_3_bk1.fits'
    output_dir = 'demo_output'
    
    # Print statistics for original
    print_stats(original)
    
    # Print statistics for processed images if they exist
    processed_files = [
        os.path.join(output_dir, 'rosat_lowpass.fits'),
        os.path.join(output_dir, 'rosat_highpass.fits'),
        os.path.join(output_dir, 'rosat_bandpass.fits'),
    ]
    
    for pfile in processed_files:
        if os.path.exists(pfile):
            print_stats(pfile)
    
    # Plot comparison
    print(f"\n{'='*60}")
    print("Generating comparison plot...")
    print(f"{'='*60}")
    plot_comparison(original, output_dir)
