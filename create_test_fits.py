#!/usr/bin/env python3
"""
Create synthetic FITS test images for the astronomy image processing pipeline.
Requires: astropy
Install: pip install astropy numpy
"""

import numpy as np
from astropy.io import fits
import sys

def create_test_image(filename, size=2048, noise_level=0.1):
    """
    Create a synthetic astronomical image with stars and noise.
    
    Args:
        filename: Output FITS filename
        size: Image size (square)
        noise_level: Gaussian noise standard deviation
    """
    # Create base image
    image = np.zeros((size, size), dtype=np.float32)
    
    # Add some "stars" (Gaussian peaks)
    num_stars = 100
    for _ in range(num_stars):
        x = np.random.randint(0, size)
        y = np.random.randint(0, size)
        intensity = np.random.uniform(50, 1000)
        sigma = np.random.uniform(1.5, 3.0)
        
        # Create Gaussian star
        y_grid, x_grid = np.ogrid[:size, :size]
        dist_sq = (x_grid - x)**2 + (y_grid - y)**2
        star = intensity * np.exp(-dist_sq / (2 * sigma**2))
        image += star
    
    # Add noise
    noise = np.random.normal(0, noise_level * np.max(image), (size, size))
    image += noise.astype(np.float32)
    
    # Add some hot pixels
    num_hot = 50
    for _ in range(num_hot):
        x = np.random.randint(0, size)
        y = np.random.randint(0, size)
        image[y, x] = np.random.uniform(1000, 5000)
    
    # Create FITS file
    hdu = fits.PrimaryHDU(image)
    hdu.writeto(filename, overwrite=True)
    
    print(f"Created {filename}: {size}x{size} pixels")
    print(f"  Min: {np.min(image):.2f}, Max: {np.max(image):.2f}")
    print(f"  Mean: {np.mean(image):.2f}, StdDev: {np.std(image):.2f}")

def main():
    if len(sys.argv) < 2:
        print("Usage: python3 create_test_fits.py <output.fits> [size]")
        print("Example: python3 create_test_fits.py test_image.fits 2048")
        sys.exit(1)
    
    filename = sys.argv[1]
    size = int(sys.argv[2]) if len(sys.argv) > 2 else 2048
    
    create_test_image(filename, size)
    print(f"\nTest image created successfully!")
    print(f"You can now process it with: ./astro_process {filename} output.fits")

if __name__ == "__main__":
    main()
