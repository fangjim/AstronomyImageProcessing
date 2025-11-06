#ifndef MEMORY_MANAGER_HPP
#define MEMORY_MANAGER_HPP

#include <cstddef>
#include <memory>
#include <cuda_runtime.h>

namespace astro {

/**
 * @brief Memory usage statistics
 */
struct MemoryStats {
    size_t totalAllocated;      // Total bytes allocated
    size_t currentUsed;         // Currently in use
    size_t peakUsage;           // Peak memory usage
    size_t numAllocations;      // Number of allocations
    size_t numDeallocations;    // Number of deallocations
    
    MemoryStats() : totalAllocated(0), currentUsed(0), peakUsage(0),
                    numAllocations(0), numDeallocations(0) {}
};

/**
 * @brief Manages GPU memory allocation and pinned host memory
 */
class MemoryManager {
public:
    MemoryManager();
    ~MemoryManager();
    
    // Delete copy constructor and assignment
    MemoryManager(const MemoryManager&) = delete;
    MemoryManager& operator=(const MemoryManager&) = delete;
    
    /**
     * @brief Allocate pinned host memory for fast CPU-GPU transfers
     * @param size Number of bytes to allocate
     * @return Pointer to pinned memory
     */
    float* allocatePinnedHost(size_t size);
    
    /**
     * @brief Free pinned host memory
     * @param ptr Pointer to free
     */
    void freePinnedHost(float* ptr);
    
    /**
     * @brief Allocate GPU device memory
     * @param size Number of bytes to allocate
     * @return Device pointer
     */
    float* allocateDevice(size_t size);
    
    /**
     * @brief Free GPU device memory
     * @param ptr Device pointer to free
     */
    void freeDevice(float* ptr);
    
    /**
     * @brief Copy data from host to device (synchronous)
     * @param dst Device pointer
     * @param src Host pointer
     * @param size Number of bytes
     */
    void copyHostToDevice(float* dst, const float* src, size_t size);
    
    /**
     * @brief Copy data from device to host (synchronous)
     * @param dst Host pointer
     * @param src Device pointer
     * @param size Number of bytes
     */
    void copyDeviceToHost(float* dst, const float* src, size_t size);
    
    /**
     * @brief Copy data from host to device asynchronously
     * @param dst Device pointer
     * @param src Host pointer
     * @param size Number of bytes
     * @param stream CUDA stream for async operation
     */
    void copyHostToDeviceAsync(float* dst, const float* src, size_t size, cudaStream_t stream);
    
    /**
     * @brief Copy data from device to host asynchronously
     * @param dst Host pointer
     * @param src Device pointer
     * @param size Number of bytes
     * @param stream CUDA stream for async operation
     */
    void copyDeviceToHostAsync(float* dst, const float* src, size_t size, cudaStream_t stream);
    
    /**
     * @brief Create a CUDA stream
     * @return CUDA stream handle
     */
    cudaStream_t createStream();
    
    /**
     * @brief Destroy a CUDA stream
     * @param stream Stream to destroy
     */
    void destroyStream(cudaStream_t stream);
    
    /**
     * @brief Synchronize a CUDA stream
     * @param stream Stream to synchronize
     */
    void synchronizeStream(cudaStream_t stream);
    
    /**
     * @brief Get total GPU memory available
     * @return Total memory in bytes
     */
    size_t getTotalGPUMemory() const;
    
    /**
     * @brief Get free GPU memory available
     * @return Free memory in bytes
     */
    size_t getFreeGPUMemory() const;
    
    /**
     * @brief Get memory usage statistics
     * @return MemoryStats structure
     */
    MemoryStats getMemoryStats() const;
    
    /**
     * @brief Reset memory statistics
     */
    void resetStats();
    
    /**
     * @brief Print memory statistics
     */
    void printStats() const;
    
private:
    MemoryStats stats_;
    
    void checkCudaError(cudaError_t error, const char* message);
    void updateStats(size_t allocSize, bool isAllocation);
};

} // namespace astro

#endif // MEMORY_MANAGER_HPP
