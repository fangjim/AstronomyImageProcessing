#!/usr/bin/env python3
"""
Quick viewer for demo output images
Opens all visualization PNGs in the default image viewer
"""

import os
import subprocess
import sys
from pathlib import Path

def main():
    # Find PNG files in demo_output
    demo_dir = Path("demo_output")
    
    if not demo_dir.exists():
        print("❌ demo_output/ directory not found!")
        print("Run './run_demo.sh demo/HorseHead.fits' first")
        sys.exit(1)
    
    png_files = sorted(demo_dir.glob("*_visualization.png"))
    
    if not png_files:
        print("❌ No visualization files found in demo_output/")
        print("Run './run_demo.sh demo/HorseHead.fits' first")
        sys.exit(1)
    
    print(f"Found {len(png_files)} visualization files:")
    for f in png_files:
        print(f"  • {f.name}")
    
    print("\nOpening visualizations...")
    
    # Try to open with system default viewer
    for png in png_files:
        try:
            if sys.platform == "darwin":  # macOS
                subprocess.run(["open", str(png)])
            elif sys.platform == "win32":  # Windows
                os.startfile(str(png))
            else:  # Linux
                subprocess.run(["xdg-open", str(png)])
            print(f"✓ Opened {png.name}")
        except Exception as e:
            print(f"❌ Could not open {png.name}: {e}")
            print(f"   Manual: {png.absolute()}")

if __name__ == "__main__":
    main()
