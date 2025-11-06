# Team Collaboration Quick Reference

## 🚀 Quick Start for New Team Members

### 1. Clone the Repository
```bash
git clone https://github.com/fangjim/AstronomyImageProcessing.git
cd AstronomyImageProcessing
```

### 2. Read the Setup Guide
Open `SETUP.md` and follow instructions for your operating system.

**Key dependencies to install:**
- CFITSIO library
- CUDA Toolkit 12.3+
- CMake 3.18+
- GCC/G++ compiler

### 3. Configure Your Environment
```bash
# Copy VS Code template
cp .vscode/c_cpp_properties.json.example .vscode/c_cpp_properties.json

# Edit paths if your CUDA installation differs
nano .vscode/c_cpp_properties.json
```

### 4. Build and Test
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
ctest --verbose
```

---

## 📁 Important Files for Collaborators

| File | Purpose | Action |
|------|---------|--------|
| `SETUP.md` | **Start here!** Environment setup instructions | Read first |
| `CONTRIBUTING.md` | Development workflow, code standards | Follow when coding |
| `REPOSITORY.md` | What to commit, what not to commit | Reference before commits |
| `BUILD.md` | Detailed build instructions | Reference if build fails |
| `QUICKSTART.md` | Quick usage guide | See examples |
| `.vscode/c_cpp_properties.json.example` | VS Code config template | Copy and customize |

---

## 🔧 What You Need to Set Up Locally

These are **NOT** in the repository and must be configured:

1. **.vscode/c_cpp_properties.json**
   ```bash
   cp .vscode/c_cpp_properties.json.example .vscode/c_cpp_properties.json
   # Edit CUDA paths if needed
   ```

2. **Build directory**
   ```bash
   mkdir build
   ```

3. **Dependencies** (install via package manager)
   - CFITSIO: `sudo dnf install cfitsio-devel` (Fedora)
   - CUDA: Follow instructions in `SETUP.md`

---

## 🌳 Git Workflow

### Creating a Feature Branch
```bash
# Start from main
git checkout main
git pull origin main

# Create feature branch
git checkout -b feature/your-feature-name
```

### Making Changes
```bash
# Edit files...
# Build and test
cd build
make -j$(nproc)
ctest --verbose

# Commit
git add <files>
git commit -m "feat(module): description"

# Push
git push origin feature/your-feature-name
```

### Opening Pull Request
1. Go to GitHub repository
2. Click "Pull Request" 
3. Fill out template (see `CONTRIBUTING.md`)
4. Request review from team

---

## ✅ Pre-Commit Checklist

Before pushing changes:

- [ ] Code compiles without warnings
- [ ] All tests pass (`ctest --verbose`)
- [ ] New code has unit tests
- [ ] Code follows style guide (see `CONTRIBUTING.md`)
- [ ] Commit messages follow convention
- [ ] No machine-specific files added (check with `git status`)

---

## 🚫 Do NOT Commit

These are excluded by `.gitignore`:

- ❌ `build/` directory
- ❌ `.vscode/c_cpp_properties.json` (use `.example` instead)
- ❌ `*.fits` files (test data)
- ❌ `compile_commands.json`
- ❌ Any file with absolute paths to your machine

**When in doubt**: Check `REPOSITORY.md`

---

## 🆘 Common Issues

### Issue: IntelliSense errors for CUDA headers
**Solution**: 
```bash
cp .vscode/c_cpp_properties.json.example .vscode/c_cpp_properties.json
# Adjust CUDA paths in the file
```

### Issue: CMake can't find CFITSIO
**Solution**:
```bash
# Fedora
sudo dnf install cfitsio-devel

# Ubuntu
sudo apt-get install libcfitsio-dev
```

### Issue: Tests fail with "CUDA out of memory"
**Solution**: Use smaller test images or close other GPU applications

### Issue: Git wants to commit .vscode/c_cpp_properties.json
**Solution**: It's already in `.gitignore`, don't force-add it. Use the `.example` template instead.

---

## 📞 Getting Help

1. **Check documentation**: Start with `SETUP.md` or `CONTRIBUTING.md`
2. **Search issues**: Check GitHub issues for similar problems
3. **Ask the team**:
   - Jim Fang (Project Lead): jlf4272@eid.utexas.edu
   - Matthew Olan: molanuts@gmail.com
   - Micah Chen: micahchen@utexas.edu
   - Harvey Li: liharvey9999@gmail.com

---

## 📊 Current Development Status

**Active Branch**: `jim`
**Main Branch**: `main`

**Recent Updates**:
- ✅ Complete C++/CUDA implementation
- ✅ Google Test framework integration
- ✅ Enhanced FITS I/O with metadata support
- ✅ Async memory transfers with CUDA streams
- ✅ Comprehensive documentation

**Next Steps**:
- See project board on GitHub
- Check open issues for tasks to pick up

---

## 🎯 Quick Commands Reference

```bash
# Setup
git clone https://github.com/fangjim/AstronomyImageProcessing.git
cd AstronomyImageProcessing
cp .vscode/c_cpp_properties.json.example .vscode/c_cpp_properties.json

# Build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Test
ctest --verbose

# Run
cd ..
./build/astro_process input.fits output.fits --filter lowpass --cutoff 0.1

# Development
git checkout -b feature/my-feature
# ... make changes ...
git add <files>
git commit -m "feat: description"
git push origin feature/my-feature
```

---

**Welcome to the team! 🚀✨**

For detailed information, see:
- Environment setup → `SETUP.md`
- Development workflow → `CONTRIBUTING.md`
- What to commit → `REPOSITORY.md`
