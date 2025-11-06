# Contributing to Astronomy Image Processing Suite

Thank you for contributing to the Astronomy Image Processing Suite! This document provides guidelines for contributing to the project.

## Table of Contents

- [Getting Started](#getting-started)
- [Development Workflow](#development-workflow)
- [Code Standards](#code-standards)
- [Testing Guidelines](#testing-guidelines)
- [Commit Messages](#commit-messages)
- [Pull Request Process](#pull-request-process)
- [Code Review Guidelines](#code-review-guidelines)

---

## Getting Started

### Prerequisites

1. Complete the environment setup from [SETUP.md](SETUP.md)
2. Verify your development environment passes all checks
3. Familiarize yourself with the codebase structure (see [FEATURES.md](FEATURES.md))

### Initial Setup

```bash
# Clone the repository
git clone https://github.com/fangjim/AstronomyImageProcessing.git
cd AstronomyImageProcessing

# Set up your local configuration
cp .vscode/c_cpp_properties.json.example .vscode/c_cpp_properties.json

# Build and test
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)
ctest --verbose
```

---

## Development Workflow

### 1. Branch Naming Convention

Use descriptive branch names following this pattern:

- `feature/feature-name` - New features
- `bugfix/bug-description` - Bug fixes
- `hotfix/critical-issue` - Critical production fixes
- `refactor/component-name` - Code refactoring
- `docs/documentation-update` - Documentation changes
- `test/test-description` - Test additions/improvements

**Examples:**
```bash
git checkout -b feature/adaptive-histogram-equalization
git checkout -b bugfix/fits-header-parsing-crash
git checkout -b refactor/memory-manager-cleanup
```

### 2. Starting Work

```bash
# Always start from the latest main branch
git checkout main
git pull origin main

# Create your feature branch
git checkout -b feature/your-feature-name

# Make your changes
# ... edit files ...

# Build and test frequently
cd build
make -j$(nproc)
ctest --verbose
```

### 3. During Development

- **Commit early and often** with meaningful messages
- **Run tests** before committing
- **Keep commits atomic** - one logical change per commit
- **Rebase on main** regularly to avoid conflicts

```bash
# Fetch latest changes
git fetch origin

# Rebase your branch on main
git rebase origin/main

# If conflicts occur, resolve them and continue
git add <resolved-files>
git rebase --continue
```

---

## Code Standards

### C++ Style Guidelines

We follow a modified version of the **Google C++ Style Guide**.

#### File Organization

```cpp
// 1. Copyright/License header (if applicable)
// 2. Header guard (for .hpp files)
// 3. Includes (grouped and sorted)
//    - System headers
//    - Third-party headers
//    - Project headers
// 4. Namespace declarations
// 5. Forward declarations
// 6. Class/function definitions
```

**Example:**
```cpp
#pragma once

#include <vector>
#include <memory>

#include <cuda_runtime.h>
#include <fitsio.h>

#include "memory_manager.hpp"

namespace astro {

class ImageProcessor {
public:
    ImageProcessor();
    ~ImageProcessor();
    
    void processImage(const std::vector<float>& data);
    
private:
    std::unique_ptr<MemoryManager> memory_manager_;
};

}  // namespace astro
```

#### Naming Conventions

- **Classes/Structs**: `PascalCase` (e.g., `FITSReader`, `MemoryManager`)
- **Functions/Methods**: `camelCase` (e.g., `allocateMemory`, `readFitsFile`)
- **Variables**: `snake_case` (e.g., `pixel_count`, `device_ptr`)
- **Constants**: `kPascalCase` (e.g., `kMaxImageSize`, `kDefaultBlockSize`)
- **Private Members**: trailing underscore (e.g., `data_`, `device_memory_`)
- **Enums**: `PascalCase` with `PascalCase` values (e.g., `FilterType::Lowpass`)

**Example:**
```cpp
class ImageProcessor {
public:
    static constexpr int kMaxImageSize = 8192;
    
    void processImage(const float* data, size_t pixel_count);
    
private:
    float* device_memory_;
    size_t allocated_bytes_;
};
```

#### Formatting Rules

- **Indentation**: 4 spaces (no tabs)
- **Line Length**: 100 characters maximum
- **Braces**: Opening brace on same line (K&R style)

```cpp
// Good
if (condition) {
    doSomething();
} else {
    doSomethingElse();
}

// Function definitions
void functionName(int param1, float param2) {
    // implementation
}
```

#### Comments

- Use `//` for single-line comments
- Use `/* */` for multi-line comments
- Document all public APIs with Doxygen-style comments

```cpp
/**
 * @brief Allocates device memory for image processing
 * 
 * @param size_bytes Number of bytes to allocate
 * @return Pointer to allocated device memory, or nullptr on failure
 * 
 * @note Caller is responsible for freeing memory with freeDeviceMemory()
 */
float* allocateDeviceMemory(size_t size_bytes);
```

### CUDA-Specific Guidelines

#### Kernel Naming

- Prefix kernel functions with `__global__`
- Use descriptive names ending in `Kernel`

```cpp
__global__ void applyFilterKernel(cufftComplex* freq_data, 
                                   int width, int height,
                                   FilterType filter_type,
                                   float cutoff_freq);
```

#### Memory Management

- Always check CUDA errors
- Use RAII wrappers when possible
- Prefer `cudaMallocManaged` for prototyping, explicit transfers for production

```cpp
// Check errors
cudaError_t err = cudaMalloc(&device_ptr, size);
if (err != cudaSuccess) {
    throw std::runtime_error("CUDA allocation failed: " + 
                            std::string(cudaGetErrorString(err)));
}

// RAII wrapper
class CudaMemory {
public:
    CudaMemory(size_t size) {
        cudaMalloc(&ptr_, size);
    }
    ~CudaMemory() {
        cudaFree(ptr_);
    }
    // ... copy/move constructors ...
private:
    void* ptr_;
};
```

#### Kernel Launch Parameters

- Document thread block dimensions
- Use descriptive variable names

```cpp
// Good
const int kBlockSize = 256;
const int grid_size = (total_pixels + kBlockSize - 1) / kBlockSize;
kernelFunction<<<grid_size, kBlockSize>>>(data, total_pixels);

// Bad
kernelFunction<<<100, 256>>>(data, n);
```

---

## Testing Guidelines

### Unit Tests

- All new features **must** include unit tests
- Use Google Test framework
- Test both success and failure cases
- Test edge cases and boundary conditions

#### Test Structure

```cpp
#include <gtest/gtest.h>
#include "your_module.hpp"

// Test fixture
class YourModuleTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize test resources
    }
    
    void TearDown() override {
        // Clean up
    }
    
    // Test helper members
    YourModule module_;
};

// Test cases
TEST_F(YourModuleTest, HandlesValidInput) {
    EXPECT_EQ(module_.process(valid_input), expected_output);
}

TEST_F(YourModuleTest, ThrowsOnInvalidInput) {
    EXPECT_THROW(module_.process(invalid_input), std::runtime_error);
}

TEST_F(YourModuleTest, HandlesBoundaryConditions) {
    EXPECT_NO_THROW(module_.process(empty_input));
    EXPECT_NO_THROW(module_.process(max_size_input));
}
```

#### Running Tests

```bash
# Run all tests
cd build
ctest --verbose

# Run specific test suite
./tests/test_fits_io

# Run tests with Google Test filter
./tests/test_memory_manager --gtest_filter=MemoryManagerTest.AllocatePinnedMemory
```

### Integration Tests

- Test interaction between modules
- Verify end-to-end pipeline functionality
- Use realistic test data

```bash
# Create test data
python3 create_test_fits.py test_galaxy.fits 2048

# Run integration test
./build/astro_process test_galaxy.fits output.fits --filter lowpass --cutoff 0.1

# Verify output
python3 verify_output.py output.fits
```

### Performance Tests

- Include performance benchmarks for critical code paths
- Document expected performance metrics

```cpp
TEST_F(MemoryManagerTest, TransferBandwidth) {
    const size_t data_size = 100 * 1024 * 1024;  // 100 MB
    
    auto start = std::chrono::high_resolution_clock::now();
    manager_.copyHostToDevice(host_data, device_data, data_size);
    cudaDeviceSynchronize();
    auto end = std::chrono::high_resolution_clock::now();
    
    double elapsed = std::chrono::duration<double>(end - start).count();
    double bandwidth = (data_size / (1024.0 * 1024.0 * 1024.0)) / elapsed;  // GB/s
    
    std::cout << "Transfer bandwidth: " << bandwidth << " GB/s" << std::endl;
    EXPECT_GT(bandwidth, 5.0);  // Expect at least 5 GB/s on PCIe 3.0
}
```

---

## Commit Messages

### Format

```
<type>(<scope>): <subject>

<body>

<footer>
```

### Types

- `feat`: New feature
- `fix`: Bug fix
- `refactor`: Code refactoring (no functional changes)
- `perf`: Performance improvement
- `test`: Adding or updating tests
- `docs`: Documentation changes
- `build`: Build system or dependencies changes
- `ci`: CI/CD configuration changes
- `style`: Code style changes (formatting, whitespace)

### Examples

```
feat(fits-io): Add support for compressed FITS files

Implement CFITSIO compressed image handling with automatic
decompression on read. Supports Rice, GZIP, and PLIO compression.

Closes #42
```

```
fix(memory-manager): Prevent memory leak in async transfers

Release pinned memory buffers after stream synchronization.
Added RAII wrapper to ensure cleanup on exception paths.

Fixes #58
```

```
perf(fft-processor): Optimize filter kernel launch parameters

Increased thread block size from 128 to 256, reducing kernel
launch overhead. Measured 15% performance improvement on RTX 3080.
```

### Rules

- Use imperative mood ("Add feature" not "Added feature")
- Keep subject line ≤ 50 characters
- Capitalize subject line
- No period at end of subject
- Separate subject from body with blank line
- Wrap body at 72 characters
- Reference issues/PRs in footer

---

## Pull Request Process

### Before Submitting

- [ ] All tests pass (`ctest --verbose`)
- [ ] Code follows style guidelines
- [ ] New features have unit tests
- [ ] Documentation updated (if applicable)
- [ ] No warnings during compilation
- [ ] Commit messages follow convention
- [ ] Branch is up-to-date with `main`

### PR Template

When opening a PR, include:

```markdown
## Description
Brief description of changes

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Performance improvement
- [ ] Refactoring
- [ ] Documentation update

## Testing
- Describe tests added/modified
- Include performance metrics (if applicable)

## Checklist
- [ ] Tests pass locally
- [ ] Code follows style guide
- [ ] Documentation updated
- [ ] No new warnings

## Related Issues
Closes #<issue-number>
```

### Review Process

1. **Automated Checks**: CI/CD must pass (build, tests, linting)
2. **Code Review**: At least one approval from team member required
3. **Address Feedback**: Make requested changes, push updates
4. **Merge**: Squash-merge or rebase-merge (maintain clean history)

---

## Code Review Guidelines

### For Reviewers

#### What to Look For

- **Correctness**: Does the code do what it's supposed to?
- **Testing**: Are there adequate tests?
- **Performance**: Are there obvious performance issues?
- **Readability**: Is the code easy to understand?
- **Security**: Are there potential security issues?
- **Error Handling**: Are errors handled properly?
- **Documentation**: Are APIs documented?

#### Review Etiquette

- Be respectful and constructive
- Explain *why* changes are needed
- Distinguish between *required* and *optional* changes
- Acknowledge good work

**Examples:**
```
✅ "Consider using std::unique_ptr here to avoid manual memory management"
✅ "Nice optimization! Have you benchmarked the performance improvement?"
✅ "Required: Add error checking after cudaMalloc()"
✅ "Optional/Nit: Variable name could be more descriptive"

❌ "This is wrong"
❌ "Why didn't you do X?"
```

### For Authors

- **Respond to all comments**
- **Ask for clarification** if feedback is unclear
- **Don't take feedback personally**
- **Mark resolved comments** as resolved
- **Request re-review** after making changes

---

## Repository Structure

```
AstronomyImageProcessing/
├── include/              # Public header files
│   ├── fits_io.hpp
│   ├── memory_manager.hpp
│   ├── fft_processor.hpp
│   └── preprocessing.hpp
├── src/                  # Implementation files
│   ├── fits_io.cpp
│   ├── memory_manager.cpp
│   ├── preprocessing.cpp
│   ├── main.cpp
│   └── cuda/            # CUDA kernels
│       └── fft_processor.cu
├── tests/               # Unit tests
│   ├── test_fits_io.cpp
│   └── test_memory_manager.cpp
├── docs/                # Documentation
├── build/               # Build artifacts (not tracked)
├── .vscode/             # VS Code config (not tracked)
├── CMakeLists.txt       # Build configuration
└── README.md
```

---

## Additional Resources

- [SETUP.md](SETUP.md) - Environment setup guide
- [BUILD.md](BUILD.md) - Build instructions
- [FEATURES.md](FEATURES.md) - Feature documentation
- [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)
- [CUDA Programming Guide](https://docs.nvidia.com/cuda/cuda-c-programming-guide/)

---

## Questions?

Contact the project maintainers:
- **Jim Fang** - jlf4272@eid.utexas.edu (Project Lead)
- **Matthew Olan** - molanuts@gmail.com
- **Micah Chen** - micahchen@utexas.edu
- **Harvey Li** - liharvey9999@gmail.com

---

**Last Updated**: November 6, 2025
