# Conda Environment Guide

This project uses a standardized conda environment to ensure reproducibility across different systems.

## 🎯 Why Use Conda Environment?

✅ **Consistent GCC version** (11.4 - compatible with CUDA 12.3)
✅ **Isolated dependencies** (won't conflict with system packages)
✅ **Easy setup** (one command for all dependencies)
✅ **Reproducible builds** (everyone uses same versions)
✅ **Cross-platform** (works on different Linux distros)

---

## 🚀 Quick Start

### 1. Create the Environment

```bash
# Create environment from environment.yml
./setup_env.sh
```

This installs:
- GCC/G++ 11.4 (CUDA-compatible)
- CMake 3.18+
- CFITSIO library
- Python 3.10 with scientific packages (astropy, matplotlib, numpy)

### 2. Activate the Environment

```bash
conda activate astro-processing
```

### 3. Run the Demo

```bash
./demo.sh
```

---

## 📋 Environment Details

The environment includes:

### Build Tools
- `gcc_linux-64=11.4` - C compiler compatible with CUDA 12.3
- `gxx_linux-64=11.4` - C++ compiler
- `cmake>=3.18` - Build system
- `make` - Build automation

### Scientific Libraries
- `cfitsio` - FITS file I/O library

### Python Packages
- `python=3.10` - Python interpreter
- `astropy` - Astronomy data formats and tools
- `matplotlib` - Plotting and visualization
- `numpy` - Numerical computing
- `scipy` - Scientific computing
- `pytest` - Testing framework

---

## 🔧 Common Commands

### Check Active Environment
```bash
echo $CONDA_DEFAULT_ENV
# Should show: astro-processing
```

### List Installed Packages
```bash
conda list
```

### Verify GCC Version
```bash
gcc --version
# Should show: gcc (conda-forge gcc 11.4.0-1) 11.4.0
```

### Update Environment
```bash
# After modifying environment.yml
conda env update -f environment.yml --prune
```

### Deactivate Environment
```bash
conda deactivate
```

### Remove Environment
```bash
conda env remove -n astro-processing
```

---

## 🏗️ Building the Project

### Using the Demo Script (Recommended)
```bash
conda activate astro-processing
./demo.sh
```

### Manual Build
```bash
conda activate astro-processing

# Set compiler environment variables (done automatically by demo.sh)
export CC=$CONDA_PREFIX/bin/x86_64-conda-linux-gnu-gcc
export CXX=$CONDA_PREFIX/bin/x86_64-conda-linux-gnu-g++
export PATH=/usr/local/cuda/bin:$PATH
export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH

# Build
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
cd ..
```

---

## 🧪 Running Tests

```bash
conda activate astro-processing
cd build
ctest --verbose
```

---

## 📊 Visualization

The environment includes Python packages for visualization:

```bash
conda activate astro-processing

# View results
python3 view_results.py

# Or use Python interactively
python3
>>> from astropy.io import fits
>>> import matplotlib.pyplot as plt
>>> data = fits.getdata('rosat_pspc_rdf2_3_bk1.fits')
>>> plt.imshow(data)
>>> plt.show()
```

---

## 🔍 Troubleshooting

### Issue: "conda: command not found"

**Solution**: Install Miniconda:
```bash
wget https://repo.anaconda.com/miniconda/Miniconda3-latest-Linux-x86_64.sh
bash Miniconda3-latest-Linux-x86_64.sh
# Follow prompts, then restart terminal
```

### Issue: "CUDA not found" during CMake

**Solution**: Ensure CUDA is in PATH:
```bash
export PATH=/usr/local/cuda/bin:$PATH
export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH

# Or add to ~/.bashrc:
echo 'export PATH=/usr/local/cuda/bin:$PATH' >> ~/.bashrc
echo 'export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH' >> ~/.bashrc
source ~/.bashrc
```

### Issue: "Environment already exists"

**Solution**: Remove and recreate:
```bash
conda env remove -n astro-processing
./setup_env.sh
```

### Issue: Wrong GCC version being used

**Solution**: Verify conda environment is active and compilers are from conda:
```bash
conda activate astro-processing
which gcc
# Should show: /home/YOUR_USER/miniconda3/envs/astro-processing/bin/gcc

gcc --version
# Should show version 11.4.0
```

---

## 📦 Exporting Environment

To share exact package versions:

```bash
# Export full environment
conda env export > environment_full.yml

# Export only explicitly installed packages (cleaner)
conda env export --from-history > environment.yml
```

---

## 🌍 Environment for Collaborators

### For Team Members:

1. **Clone the repository**:
   ```bash
   git clone https://github.com/fangjim/AstronomyImageProcessing.git
   cd AstronomyImageProcessing
   ```

2. **Create the environment**:
   ```bash
   ./setup_env.sh
   ```

3. **Activate and build**:
   ```bash
   conda activate astro-processing
   ./demo.sh
   ```

That's it! No need to manually install GCC, CFITSIO, or Python packages.

---

## 🔄 Updating the Environment

If you need to add new dependencies:

1. **Edit `environment.yml`**:
   ```yaml
   dependencies:
     - new-package-name
   ```

2. **Update the environment**:
   ```bash
   conda env update -f environment.yml --prune
   ```

3. **Commit the changes**:
   ```bash
   git add environment.yml
   git commit -m "deps: Add new-package-name to conda environment"
   ```

---

## 💡 Best Practices

1. **Always activate before building**:
   ```bash
   conda activate astro-processing
   ```

2. **Keep environment.yml in git**:
   - ✅ Commit `environment.yml`
   - ❌ Don't commit `environment_full.yml` (too specific)

3. **Use environment-specific scripts**:
   - `demo.sh` checks if environment is active
   - Fails gracefully with helpful message

4. **Document changes**:
   - If you modify `environment.yml`, update this guide

---

## 📊 Environment vs System Packages

| Package | Conda Environment | System (Fedora) |
|---------|-------------------|-----------------|
| GCC | 11.4.0 (conda) | 15.x (incompatible) |
| CFITSIO | conda-forge | dnf package |
| Python | 3.10 (isolated) | System Python |
| Libraries | In `$CONDA_PREFIX` | In `/usr/lib` |

**Benefit**: No conflicts with system packages!

---

## 🎓 For Presentations/Demos

When demonstrating the project:

```bash
# Show environment setup
cat environment.yml

# Show it's easy to create
./setup_env.sh

# Show it's easy to use
conda activate astro-processing
./demo.sh
```

**Key talking points**:
- "Reproducible environment with one command"
- "GCC 11 automatically selected (CUDA-compatible)"
- "All dependencies managed by conda"
- "Works on any Linux system with conda installed"

---

## 📚 Further Reading

- [Conda User Guide](https://docs.conda.io/projects/conda/en/latest/user-guide/)
- [Conda Environment Management](https://docs.conda.io/projects/conda/en/latest/user-guide/tasks/manage-environments.html)
- [Conda-Forge Channel](https://conda-forge.org/)

---

**Summary**: The conda environment provides a clean, reproducible build environment that works across different systems. Just activate and go!
