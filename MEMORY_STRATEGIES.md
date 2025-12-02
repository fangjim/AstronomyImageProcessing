# Memory Management Strategies for Large-Scale Processing

## Problem: Working Set Too Large for GPU VRAM

### Current Implementation Analysis

**Memory Requirements per Image:**
```cpp
// For image of size W×H:
size_t input_size = W * H * sizeof(float);           // 4 bytes/pixel
size_t output_size = W * H * sizeof(float);          // 4 bytes/pixel
size_t freq_size = W * (H/2 + 1) * sizeof(cufftComplex);  // 8 bytes/complex
```

**Example Calculations:**

| Image Size | Input | Output | Frequency | Total | Fits in 8GB? |
|------------|-------|--------|-----------|-------|--------------|
| 512×512    | 1 MB  | 1 MB   | 2.1 MB    | 4 MB  | ✅ Yes (0.05%) |
| 4096×4096  | 64 MB | 64 MB  | 130 MB    | 258 MB| ✅ Yes (3.2%)  |
| 8192×8192  | 256 MB| 256 MB | 520 MB    | 1 GB  | ✅ Yes (12.5%) |
| 16384×16384| 1 GB  | 1 GB   | 2 GB      | 4 GB  | ⚠️ Tight (50%) |
| 32768×32768| 4 GB  | 4 GB   | 8 GB      | 16 GB | ❌ No (200%)   |

**Batch Processing:**
```
10× 8192×8192 images = 10 GB → Exceeds 8 GB VRAM ❌
```

---

## Strategy 1: Adaptive Batch Sizing (Your Proposal) ✅

### Implementation

**Calculate Safe Batch Size:**
```cpp
size_t calculateMaxBatchSize(int width, int height) {
    size_t freeMemory = memManager.getFreeGPUMemory();
    size_t perImageMemory = calculateImageMemory(width, height);
    
    // Use 80% of free memory to leave headroom
    size_t safeMemory = static_cast<size_t>(freeMemory * 0.8);
    
    size_t maxBatch = safeMemory / perImageMemory;
    return std::max(size_t(1), maxBatch);  // At least 1 image
}

size_t calculateImageMemory(int width, int height) {
    size_t input = width * height * sizeof(float);
    size_t output = width * height * sizeof(float);
    size_t freq = width * (height/2 + 1) * sizeof(cufftComplex);
    return input + output + freq;
}
```

**Batch Processing Loop:**
```cpp
void processBatch(std::vector<std::string>& inputFiles,
                  std::vector<std::string>& outputFiles,
                  FilterType filterType, float cutoffFreq) {
    
    // Determine batch size based on first image
    FITSReader reader(inputFiles[0]);
    auto firstImage = reader.read();
    
    size_t batchSize = calculateMaxBatchSize(firstImage.width, 
                                             firstImage.height);
    
    std::cout << "Processing " << inputFiles.size() << " images in batches of " 
              << batchSize << std::endl;
    
    // Process in batches
    for (size_t i = 0; i < inputFiles.size(); i += batchSize) {
        size_t currentBatch = std::min(batchSize, 
                                       inputFiles.size() - i);
        
        std::cout << "Batch " << (i/batchSize + 1) 
                  << ": Processing images " << i << " to " 
                  << (i + currentBatch - 1) << std::endl;
        
        // Process this batch
        for (size_t j = 0; j < currentBatch; ++j) {
            processImage(inputFiles[i+j], outputFiles[i+j], 
                        filterType, cutoffFreq);
        }
        
        // Optional: Explicit cleanup between batches
        cudaDeviceSynchronize();
    }
}
```

### Trade-offs

**Pros:**
- ✅ Prevents OOM errors
- ✅ Scales to arbitrarily large datasets
- ✅ Automatic adaptation to GPU memory
- ✅ Simple to implement
- ✅ No changes to existing processing code

**Cons:**
- ❌ Slower for large datasets (serial processing)
- ❌ GPU may be underutilized (sitting idle between batches)
- ❌ More disk I/O (can't pipeline reads)

**Performance Impact:**
```
Sequential batches:
Time = (numImages / batchSize) × (batchProcessTime + overhead)

Example: 100 images, batch size 5
Time = (100/5) × (250ms + 50ms) = 20 × 300ms = 6 seconds
```

---

## Strategy 2: Tile-Based Processing (For Very Large Images)

### Problem
Single 32768×32768 image = 16 GB (exceeds VRAM)

### Solution: Process in Tiles

**Divide Image into Overlapping Tiles:**
```
Original 32768×32768 image:
┌─────────────────────────────────┐
│  Tile 1  │  Tile 2  │  Tile 3  │
├──────────┼──────────┼──────────┤
│  Tile 4  │  Tile 5  │  Tile 6  │
├──────────┼──────────┼──────────┤
│  Tile 7  │  Tile 8  │  Tile 9  │
└─────────────────────────────────┘

Each tile: 8192×8192 + 512 overlap = manageable
```

**Implementation:**
```cpp
void processTiledImage(const std::string& inputFile,
                       const std::string& outputFile,
                       FilterType filterType, float cutoffFreq) {
    
    FITSReader reader(inputFile);
    auto fullImage = reader.read();
    
    const int tileSize = 4096;
    const int overlap = 256;  // For FFT edge effects
    
    FitsImage outputImage = fullImage;  // Copy metadata
    
    // Process each tile
    for (int ty = 0; ty < fullImage.height; ty += tileSize - overlap) {
        for (int tx = 0; tx < fullImage.width; tx += tileSize - overlap) {
            // Extract tile with overlap
            auto tile = extractTile(fullImage, tx, ty, 
                                   tileSize, overlap);
            
            // Process tile on GPU
            processTile(tile, filterType, cutoffFreq);
            
            // Merge back (excluding overlap)
            mergeTile(outputImage, tile, tx, ty, overlap);
        }
    }
    
    // Write result
    FITSWriter writer(outputFile);
    writer.write(outputImage);
}
```

### Trade-offs

**Pros:**
- ✅ Can process arbitrarily large images
- ✅ Constant GPU memory usage
- ✅ Good cache locality per tile

**Cons:**
- ❌ Need overlap to avoid edge artifacts
- ❌ Complex blending at tile boundaries
- ❌ More CPU overhead
- ❌ FFT edge effects need careful handling

**Best for:**
- Single massive images (> 16K×16K)
- Memory-constrained GPUs (< 4 GB)

---

## Strategy 3: Streaming/Pipelining (Advanced)

### Overlap CPU and GPU Work

**Problem with Simple Batching:**
```
CPU: [Read] [Wait────] [Read] [Wait────] [Read]
GPU:        [Process]        [Process]
     ↑ GPU idle     ↑ GPU idle
```

**Solution: Pipeline Operations:**
```
CPU: [Read₁][Read₂][Read₃][Read₄]...
GPU:        [Proc₁][Proc₂][Proc₃]...
DMA:  [H→D₁][H→D₂][D→H₁][H→D₃][D→H₂]...
```

**Implementation with Multiple Streams:**
```cpp
void processPipelined(std::vector<std::string>& files,
                      FilterType filterType, float cutoffFreq) {
    
    const int NUM_STREAMS = 3;
    std::vector<cudaStream_t> streams(NUM_STREAMS);
    std::vector<float*> d_inputs(NUM_STREAMS);
    std::vector<float*> d_outputs(NUM_STREAMS);
    std::vector<FitsImage> images(NUM_STREAMS);
    
    // Create streams
    for (int i = 0; i < NUM_STREAMS; ++i) {
        streams[i] = memManager.createStream();
        // Allocate device memory once per stream
        d_inputs[i] = memManager.allocateDevice(maxImageSize);
        d_outputs[i] = memManager.allocateDevice(maxImageSize);
    }
    
    for (size_t i = 0; i < files.size(); ++i) {
        int streamIdx = i % NUM_STREAMS;
        
        // Wait for this stream to be ready
        memManager.synchronizeStream(streams[streamIdx]);
        
        // CPU: Read next image (async to GPU)
        images[streamIdx] = readImage(files[i]);
        
        // GPU: Transfer to device (async)
        memManager.copyHostToDeviceAsync(
            d_inputs[streamIdx], 
            images[streamIdx].data.data(),
            imageSize, streams[streamIdx]);
        
        // GPU: Process (async)
        fftProcessor.applyFilterAsync(
            d_inputs[streamIdx],
            d_outputs[streamIdx],
            filterType, cutoffFreq,
            streams[streamIdx]);
        
        // GPU: Transfer back (async)
        memManager.copyDeviceToHostAsync(
            images[streamIdx].data.data(),
            d_outputs[streamIdx],
            imageSize, streams[streamIdx]);
    }
    
    // Sync all streams
    for (auto& stream : streams) {
        memManager.synchronizeStream(stream);
    }
}
```

### Trade-offs

**Pros:**
- ✅ Maximum GPU utilization
- ✅ Hides transfer latency
- ✅ Can overlap I/O with compute
- ✅ 2-3× faster than sequential

**Cons:**
- ❌ More complex code
- ❌ Requires careful synchronization
- ❌ Still limited by total memory
- ❌ Needs multiple CUDA streams

---

## Strategy 4: Out-of-Core Processing (Disk-Based)

### For Datasets Larger Than System RAM

**Problem:**
- 1000× 8192×8192 images = 250 GB
- System RAM: 16 GB ❌

**Solution: Process from Disk**
```cpp
void processOutOfCore(std::vector<std::string>& files,
                      FilterType filterType, float cutoffFreq) {
    
    for (const auto& file : files) {
        // Read one image at a time
        FITSReader reader(file);
        auto image = reader.read();
        
        // Process
        processImage(image, filterType, cutoffFreq);
        
        // Write immediately
        FITSWriter writer(getOutputPath(file));
        writer.write(image);
        
        // Image deallocates, frees RAM
    }
}
```

**Pros:**
- ✅ Unlimited dataset size
- ✅ Constant RAM usage
- ✅ Simple implementation

**Cons:**
- ❌ Slowest option (disk I/O bottleneck)
- ❌ No parallelism

---

## Strategy 5: Memory-Mapped I/O

### Efficient Disk Access

```cpp
void processMemoryMapped(const std::string& file) {
    // Map file into memory (OS handles paging)
    int fd = open(file.c_str(), O_RDONLY);
    void* mapped = mmap(NULL, fileSize, PROT_READ, 
                       MAP_PRIVATE, fd, 0);
    
    float* data = static_cast<float*>(mapped);
    
    // Process sections
    for (size_t i = 0; i < fileSize; i += chunkSize) {
        processChunk(data + i, chunkSize);
    }
    
    munmap(mapped, fileSize);
    close(fd);
}
```

**Best for:**
- Very large files
- Random access patterns
- OS handles caching automatically

---

## Strategy 6: Unified Memory (CUDA Managed Memory)

### Let CUDA Handle Memory Migration

```cpp
// Instead of separate host/device allocations
float* data;
cudaMallocManaged(&data, size);  // Accessible from CPU and GPU

// Use directly
data[i] = value;  // CPU access

// GPU access (CUDA migrates automatically)
kernel<<<grid, block>>>(data);
```

**Pros:**
- ✅ Simple programming model
- ✅ Automatic migration
- ✅ Can oversubscribe GPU memory

**Cons:**
- ❌ Performance overhead (migration)
- ❌ Page faults can be slow
- ❌ Less control over transfers
- ❌ Not optimal for all workloads

---

## Recommended Strategy for Your Use Case

### For Moderate Datasets (< 100 images, each < 8K×8K):
**Use Strategy 1: Adaptive Batch Sizing** ✅

```cpp
// Add to main.cpp
if (batchMode) {
    size_t batchSize = calculateMaxBatchSize(width, height);
    processBatch(inputFiles, outputFiles, filterType, cutoffFreq);
}
```

### For Large Single Images (> 16K×16K):
**Use Strategy 2: Tile-Based Processing** ✅

### For Many Images with Performance Critical:
**Use Strategy 3: Pipelined Processing** ✅

### For Massive Datasets (> RAM):
**Use Strategy 4: Out-of-Core** ✅

---

## Implementation Priority

### Phase 1: Basic Safety ✅ (Your Proposal)
```cpp
// Check before allocating
size_t required = calculateImageMemory(width, height);
size_t available = memManager.getFreeGPUMemory();

if (required > available * 0.9) {  // Leave 10% headroom
    throw std::runtime_error("Insufficient GPU memory");
}
```

### Phase 2: Adaptive Batching
```cpp
// Automatic batch size calculation
size_t batchSize = calculateMaxBatchSize(width, height);
```

### Phase 3: Pipelining (If needed)
```cpp
// Multi-stream overlap
processPipelined(files, filterType, cutoffFreq);
```

---

## Memory Safety Best Practices

### 1. Always Check Before Allocating
```cpp
void safeAllocate(size_t size) {
    size_t free = memManager.getFreeGPUMemory();
    if (size > free * 0.9) {
        throw std::runtime_error("Not enough GPU memory: " +
                                std::to_string(size / 1024/1024) + 
                                " MB required, " +
                                std::to_string(free / 1024/1024) + 
                                " MB available");
    }
    // ... allocate
}
```

### 2. Use RAII for Automatic Cleanup
```cpp
class GPUMemory {
    float* ptr_;
public:
    GPUMemory(size_t size) {
        ptr_ = memManager.allocateDevice(size);
    }
    ~GPUMemory() {
        memManager.freeDevice(ptr_);
    }
    float* get() { return ptr_; }
};

// Automatic cleanup when out of scope
{
    GPUMemory input(imageSize);
    GPUMemory output(imageSize);
    // ... use memory ...
}  // Automatically freed here
```

### 3. Track Memory Usage
```cpp
// Log allocations
std::cout << "Memory before: " 
          << memManager.getFreeGPUMemory() / 1024/1024 << " MB\n";
          
float* ptr = memManager.allocateDevice(size);

std::cout << "Memory after: " 
          << memManager.getFreeGPUMemory() / 1024/1024 << " MB\n";
```

### 4. Graceful Degradation
```cpp
// Try GPU, fall back to CPU if OOM
try {
    processOnGPU(image);
} catch (const std::runtime_error& e) {
    if (isOutOfMemory(e)) {
        std::cerr << "GPU OOM, falling back to CPU\n";
        processOnCPU(image);
    } else {
        throw;
    }
}
```

---

## Conclusion

Your proposed solution is **valid and practical** for real-world astronomy image processing! 

**Key Points:**
1. ✅ Adaptive batch sizing prevents OOM
2. ✅ Simple to implement
3. ✅ Scales to large datasets
4. ⚠️ Accept slower processing as trade-off
5. 🚀 Can optimize with pipelining later

**Next Steps:**
1. Implement batch size calculation
2. Add memory checks before allocation
3. Test with progressively larger images
4. Monitor GPU memory usage
5. Consider pipelining for production

The "working set too large" problem is **real and important** - your analysis shows good engineering thinking! 🎯
