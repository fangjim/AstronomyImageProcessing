#include "memory_manager.hpp"
#include <iostream>
#include <stdexcept>

namespace astro {

MemoryManager::MemoryManager() {
    // Initialize CUDA
    int deviceCount = 0;
    cudaError_t error = cudaGetDeviceCount(&deviceCount);
    checkCudaError(error, "Failed to get CUDA device count");
    
    if (deviceCount == 0) {
        throw std::runtime_error("No CUDA-capable devices found");
    }
    
    // Set device 0
    error = cudaSetDevice(0);
    checkCudaError(error, "Failed to set CUDA device");
    
    // Print device info
    cudaDeviceProp prop;
    cudaGetDeviceProperties(&prop, 0);
    std::cout << "Using GPU: " << prop.name << std::endl;
    std::cout << "Compute capability: " << prop.major << "." << prop.minor << std::endl;
    std::cout << "Total memory: " << prop.totalGlobalMem / (1024*1024) << " MB" << std::endl;
}

MemoryManager::~MemoryManager() {
    cudaDeviceReset();
}

float* MemoryManager::allocatePinnedHost(size_t size) {
    float* ptr = nullptr;
    cudaError_t error = cudaMallocHost((void**)&ptr, size);
    checkCudaError(error, "Failed to allocate pinned host memory");
    updateStats(size, true);
    return ptr;
}

void MemoryManager::freePinnedHost(float* ptr) {
    if (ptr != nullptr) {
        cudaError_t error = cudaFreeHost(ptr);
        checkCudaError(error, "Failed to free pinned host memory");
        updateStats(0, false);
    }
}

float* MemoryManager::allocateDevice(size_t size) {
    float* ptr = nullptr;
    cudaError_t error = cudaMalloc((void**)&ptr, size);
    checkCudaError(error, "Failed to allocate device memory");
    updateStats(size, true);
    return ptr;
}

void MemoryManager::freeDevice(float* ptr) {
    if (ptr != nullptr) {
        cudaError_t error = cudaFree(ptr);
        checkCudaError(error, "Failed to free device memory");
        updateStats(0, false);
    }
}

void MemoryManager::copyHostToDevice(float* dst, const float* src, size_t size) {
    cudaError_t error = cudaMemcpy(dst, src, size, cudaMemcpyHostToDevice);
    checkCudaError(error, "Failed to copy data from host to device");
}

void MemoryManager::copyDeviceToHost(float* dst, const float* src, size_t size) {
    cudaError_t error = cudaMemcpy(dst, src, size, cudaMemcpyDeviceToHost);
    checkCudaError(error, "Failed to copy data from device to host");
}

size_t MemoryManager::getTotalGPUMemory() const {
    size_t free, total;
    cudaMemGetInfo(&free, &total);
    return total;
}

size_t MemoryManager::getFreeGPUMemory() const {
    size_t free, total;
    cudaMemGetInfo(&free, &total);
    return free;
}

void MemoryManager::copyHostToDeviceAsync(float* dst, const float* src, size_t size, cudaStream_t stream) {
    cudaError_t error = cudaMemcpyAsync(dst, src, size, cudaMemcpyHostToDevice, stream);
    checkCudaError(error, "Failed to copy data from host to device asynchronously");
}

void MemoryManager::copyDeviceToHostAsync(float* dst, const float* src, size_t size, cudaStream_t stream) {
    cudaError_t error = cudaMemcpyAsync(dst, src, size, cudaMemcpyDeviceToHost, stream);
    checkCudaError(error, "Failed to copy data from device to host asynchronously");
}

cudaStream_t MemoryManager::createStream() {
    cudaStream_t stream;
    cudaError_t error = cudaStreamCreate(&stream);
    checkCudaError(error, "Failed to create CUDA stream");
    return stream;
}

void MemoryManager::destroyStream(cudaStream_t stream) {
    cudaError_t error = cudaStreamDestroy(stream);
    checkCudaError(error, "Failed to destroy CUDA stream");
}

void MemoryManager::synchronizeStream(cudaStream_t stream) {
    cudaError_t error = cudaStreamSynchronize(stream);
    checkCudaError(error, "Failed to synchronize CUDA stream");
}

MemoryStats MemoryManager::getMemoryStats() const {
    return stats_;
}

void MemoryManager::resetStats() {
    stats_ = MemoryStats();
}

void MemoryManager::printStats() const {
    std::cout << "=== Memory Statistics ===" << std::endl;
    std::cout << "Total allocated: " << stats_.totalAllocated / (1024*1024) << " MB" << std::endl;
    std::cout << "Current used: " << stats_.currentUsed / (1024*1024) << " MB" << std::endl;
    std::cout << "Peak usage: " << stats_.peakUsage / (1024*1024) << " MB" << std::endl;
    std::cout << "Allocations: " << stats_.numAllocations << std::endl;
    std::cout << "Deallocations: " << stats_.numDeallocations << std::endl;
}

void MemoryManager::updateStats(size_t allocSize, bool isAllocation) {
    if (isAllocation) {
        stats_.totalAllocated += allocSize;
        stats_.currentUsed += allocSize;
        stats_.numAllocations++;
        if (stats_.currentUsed > stats_.peakUsage) {
            stats_.peakUsage = stats_.currentUsed;
        }
    } else {
        stats_.numDeallocations++;
    }
}

void MemoryManager::checkCudaError(cudaError_t error, const char* message) {
    if (error != cudaSuccess) {
        throw std::runtime_error(std::string(message) + ": " + 
                                cudaGetErrorString(error));
    }
}

} // namespace astro
