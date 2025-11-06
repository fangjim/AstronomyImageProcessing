# Development Environment Setup Guide

This guide will help team members set up their development environment to work on the Astronomy Image Processing Suite.

## Prerequisites

### Hardware Requirements
- NVIDIA GPU with compute capability 6.0+ (Pascal architecture or newer)
- 8 GB GPU memory (minimum)
- 16 GB system RAM (recommended)

### Operating System Support
- **Linux**: Ubuntu 20.04+, Fedora 37+, or similar
- **Windows**: Windows 10/11 with WSL2 (recommended) or native
- **macOS**: Limited support (CPU only, no CUDA)

---

## Setup Instructions by Operating System

### Linux (Ubuntu/Debian)

#### 1. Install System Dependencies

```bash
# Update package manager
sudo apt-get update

# Install build tools
sudo apt-get install -y build-essential cmake git

# Install CFITSIO library
sudo apt-get install -y libcfitsio-dev

# Verify CFITSIO installation
dpkg -L libcfitsio-dev | grep fitsio.h
```

#### 2. Install NVIDIA Drivers

```bash
# Check if NVIDIA driver is already installed
nvidia-smi

# If not installed, install the driver
sudo apt-get install -y nvidia-driver-535  # or latest version

# Reboot after driver installation
sudo reboot
```

#### 3. Install CUDA Toolkit

```bash
# Download CUDA from NVIDIA (for Ubuntu 22.04 example)
wget https://developer.download.nvidia.com/compute/cuda/12.3.2/local_installers/cuda_12.3.2_545.23.08_linux.run

# Install CUDA
sudo sh cuda_12.3.2_545.23.08_linux.run

# Add CUDA to PATH
echo 'export PATH=/usr/local/cuda/bin:$PATH' >> ~/.bashrc
echo 'export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH' >> ~/.bashrc
source ~/.bashrc

# Verify CUDA installation
nvcc --version
```

**Alternative: Install from NVIDIA repository**

```bash
# Add NVIDIA package repository
sudo apt-key adv --fetch-keys https://developer.download.nvidia.com/compute/cuda/repos/ubuntu2204/x86_64/3bf863cc.pub
sudo add-apt-repository "deb https://developer.download.nvidia.com/compute/cuda/repos/ubuntu2204/x86_64/ /"

# Install CUDA
sudo apt-get update
sudo apt-get install -y cuda-toolkit-12-3

# Add to PATH
export PATH=/usr/local/cuda/bin:$PATH
export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH
```

---

### Linux (Fedora/RHEL)

#### 1. Install System Dependencies

```bash
# Update package manager
sudo dnf update

# Install build tools
sudo dnf install -y gcc gcc-c++ cmake git

# Install CFITSIO library
sudo dnf install -y cfitsio-devel

# Verify CFITSIO installation
rpm -ql cfitsio-devel | grep fitsio.h
```

#### 2. Install NVIDIA Drivers

```bash
# Check current driver
nvidia-smi

# If needed, install from RPM Fusion
sudo dnf install -y akmod-nvidia xorg-x11-drv-nvidia-cuda

# Reboot
sudo reboot
```

#### 3. Install CUDA Toolkit

```bash
# Add NVIDIA CUDA repository
sudo bash -c 'cat > /etc/yum.repos.d/cuda-fedora.repo << EOF
[cuda-fedora-x86_64]
name=cuda-fedora-x86_64
baseurl=https://developer.download.nvidia.com/compute/cuda/repos/fedora37/x86_64
enabled=1
gpgcheck=1
gpgkey=https://developer.download.nvidia.com/compute/cuda/repos/fedora37/x86_64/D42D0685.pub
EOF'

# Install CUDA toolkit
sudo dnf install -y cuda-toolkit

# Add CUDA to PATH
echo 'export PATH=/usr/local/cuda/bin:$PATH' >> ~/.bashrc
echo 'export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH' >> ~/.bashrc
source ~/.bashrc

# Verify installation
nvcc --version
```

---

### Windows with WSL2

#### 1. Install WSL2 and Ubuntu

```powershell
# In PowerShell (Administrator)
wsl --install -d Ubuntu-22.04
```

#### 2. Install NVIDIA Driver for WSL

- Download and install the **NVIDIA Windows GPU Driver** (not WSL-specific) from:
  https://www.nvidia.com/Download/index.aspx

#### 3. Inside WSL2 Ubuntu, follow the Ubuntu instructions above

**Note**: Do NOT install a driver inside WSL2 - use the Windows host driver.

---

## Project Setup

### 1. Clone the Repository

```bash
# Clone the repository
git clone https://github.com/fangjim/AstronomyImageProcessing.git
cd AstronomyImageProcessing

# Checkout development branch if needed
git checkout jim  # or your branch name
```

### 2. Configure VS Code (Recommended)

#### Install Required Extensions

```bash
# Install VS Code if not already installed
# Ubuntu/Debian:
sudo snap install --classic code

# Fedora:
sudo rpm --import https://packages.microsoft.com/keys/microsoft.asc
sudo sh -c 'echo -e "[code]\nname=Visual Studio Code\nbaseurl=https://packages.microsoft.com/yumrepos/vscode\nenabled=1\ngpgcheck=1\ngpgkey=https://packages.microsoft.com/keys/microsoft.asc" > /etc/yum.repos.d/vscode.repo'
sudo dnf install code
```

#### Required VS Code Extensions:

1. **C/C++** (ms-vscode.cpptools)
2. **CMake Tools** (ms-vscode.cmake-tools)
3. **CUDA C++** (kriegalex.vscode-cudacpp) - optional but recommended

Install from command line:
```bash
code --install-extension ms-vscode.cpptools
code --install-extension ms-vscode.cmake-tools
code --install-extension kriegalex.vscode-cudacpp
```

#### Configure VS Code Settings

The repository includes `.vscode/c_cpp_properties.json.example`. Copy it to create your local configuration:

```bash
# This file should NOT be committed (it's in .gitignore)
cp .vscode/c_cpp_properties.json.example .vscode/c_cpp_properties.json

# Update paths if your CUDA installation is different
# Edit .vscode/c_cpp_properties.json and adjust CUDA paths if needed
```

### 3. Build the Project

```bash
# Create build directory
mkdir build
cd build

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
make -j$(nproc)

# Run tests to verify installation
ctest --verbose
```

#### Expected Output:

```
Using GPU: NVIDIA GeForce RTX 3080
Compute capability: 8.6
Total memory: 10240 MB
...
Test project /path/to/AstronomyImageProcessing/build
    Start 1: FitsIOTest
1/2 Test #1: FitsIOTest .......................   Passed    0.05 sec
    Start 2: MemoryManagerTest
2/2 Test #2: MemoryManagerTest ................   Passed    0.12 sec

100% tests passed, 0 tests failed out of 2
```

### 4. Create Test Data

```bash
# Install Python dependencies for test data generation
pip install astropy numpy

# Generate test FITS image
cd ..
python3 create_test_fits.py test_input.fits 2048
```

### 5. Run the Application

```bash
# From project root
./build/astro_process test_input.fits output.fits --filter lowpass --cutoff 0.1
```

---

## Troubleshooting

### Issue: "CUDA not found" during CMake configuration

**Solution:**
```bash
# Verify CUDA is in PATH
echo $PATH | grep cuda

# If not, add it
export PATH=/usr/local/cuda/bin:$PATH
export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH

# Re-run CMake
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
```

### Issue: "CFITSIO not found"

**Ubuntu/Debian:**
```bash
sudo apt-get install libcfitsio-dev
```

**Fedora:**
```bash
sudo dnf install cfitsio-devel
```

### Issue: VS Code shows red squiggles for CUDA headers

**Solution:**
1. Ensure CUDA is installed
2. Update `.vscode/c_cpp_properties.json` with correct CUDA include path
3. Reload VS Code: `Ctrl+Shift+P` → "Developer: Reload Window"
4. Check that `compile_commands.json` was generated in `build/`

### Issue: "CUDA out of memory"

**Solution:**
```bash
# Check GPU memory
nvidia-smi

# Use smaller test images
python3 create_test_fits.py small_test.fits 512

# Or close other GPU applications
```

### Issue: Compilation errors with CUDA/GCC version mismatch

**Solution:**
```bash
# CUDA 12.x requires GCC ≤ 12.x
# Check versions
nvcc --version
gcc --version

# If GCC is too new, install compatible version
# Ubuntu:
sudo apt-get install gcc-11 g++-11
export CC=gcc-11
export CXX=g++-11

# Fedora:
sudo dnf install gcc-11 gcc-c++-11
export CC=gcc-11
export CXX=g++-11
```

---

## Verification Checklist

After setup, verify your environment:

- [ ] `nvidia-smi` shows GPU information
- [ ] `nvcc --version` shows CUDA 12.x or later
- [ ] CFITSIO headers found: `/usr/include/cfitsio/fitsio.h` or `/usr/include/fitsio.h`
- [ ] CMake completes without errors
- [ ] All tests pass with `ctest`
- [ ] Application runs and processes test images successfully
- [ ] VS Code IntelliSense works without errors

---

## Development Workflow

### 1. Before Starting Work

```bash
# Pull latest changes
git checkout main
git pull origin main

# Create feature branch
git checkout -b feature/your-feature-name
```

### 2. Making Changes

```bash
# Build and test frequently
cd build
make -j$(nproc)
ctest --verbose

# Run clang-format (if configured)
# find src include -name "*.cpp" -o -name "*.hpp" | xargs clang-format -i
```

### 3. Committing Changes

```bash
# Add changes
git add <files>

# Commit with descriptive message
git commit -m "Add feature: brief description"

# Push to remote
git push origin feature/your-feature-name
```

### 4. Opening Pull Request

- Open PR on GitHub from your branch to `main`
- Ensure CI/CD tests pass
- Request review from team members

---

## Hardware-Specific Configuration

### Setting CUDA Architecture

Edit `CMakeLists.txt` to match your GPU:

```cmake
# RTX 30xx (Ampere)
set_target_properties(astro_process PROPERTIES
    CUDA_ARCHITECTURES "86"
)

# RTX 20xx (Turing)
set_target_properties(astro_process PROPERTIES
    CUDA_ARCHITECTURES "75"
)

# GTX 10xx (Pascal)
set_target_properties(astro_process PROPERTIES
    CUDA_ARCHITECTURES "61"
)
```

Find your GPU's compute capability:
```bash
nvidia-smi --query-gpu=compute_cap --format=csv
```

---

## Additional Resources

- **CUDA Installation Guide**: https://docs.nvidia.com/cuda/cuda-installation-guide-linux/
- **CFITSIO Documentation**: https://heasarc.gsfc.nasa.gov/fitsio/
- **CMake Documentation**: https://cmake.org/documentation/
- **Project README**: [README.md](README.md)
- **Build Instructions**: [BUILD.md](BUILD.md)

---

## Getting Help

If you encounter issues not covered here:

1. Check the [BUILD.md](BUILD.md) for detailed build instructions
2. Review existing GitHub issues
3. Contact team lead: Jim Fang (jlf4272@eid.utexas.edu)
4. Post in team Slack/Discord channel

---

**Last Updated**: November 6, 2025
**CUDA Version**: 12.3
**CMake Minimum**: 3.18
