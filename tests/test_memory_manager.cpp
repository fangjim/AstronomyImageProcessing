#include "memory_manager.hpp"
#include <gtest/gtest.h>
#include <iostream>
#include <cstring>

// Test fixture for Memory Manager tests
class MemoryManagerTest : public ::testing::Test {
protected:
    astro::MemoryManager* memManager;
    
    void SetUp() override {
        memManager = new astro::MemoryManager();
    }
    
    void TearDown() override {
        delete memManager;
    }
};

TEST_F(MemoryManagerTest, AllocatePinnedMemory) {
    size_t size = 1024 * sizeof(float);
    float* pinnedPtr = memManager->allocatePinnedHost(size);
    
    ASSERT_NE(pinnedPtr, nullptr);
    
    // Write some data
    for (int i = 0; i < 1024; ++i) {
        pinnedPtr[i] = static_cast<float>(i);
    }
    
    // Verify data
    for (int i = 0; i < 1024; ++i) {
        EXPECT_FLOAT_EQ(pinnedPtr[i], static_cast<float>(i));
    }
    
    memManager->freePinnedHost(pinnedPtr);
}

TEST_F(MemoryManagerTest, AllocateDeviceMemory) {
    size_t size = 2048 * sizeof(float);
    float* devicePtr = memManager->allocateDevice(size);
    
    ASSERT_NE(devicePtr, nullptr);
    
    memManager->freeDevice(devicePtr);
}

TEST_F(MemoryManagerTest, HostDeviceTransfer) {
    const int numElements = 1000;
    size_t size = numElements * sizeof(float);
    
    // Create host data
    float* hostData = new float[numElements];
    for (int i = 0; i < numElements; ++i) {
        hostData[i] = static_cast<float>(i * 2);
    }
    
    // Allocate device memory
    float* devicePtr = memManager->allocateDevice(size);
    
    // Copy to device
    memManager->copyHostToDevice(devicePtr, hostData, size);
    
    // Copy back to host
    float* resultData = new float[numElements];
    memManager->copyDeviceToHost(resultData, devicePtr, size);
    
    // Verify
    for (int i = 0; i < numElements; ++i) {
        EXPECT_FLOAT_EQ(resultData[i], hostData[i]);
    }
    
    // Cleanup
    memManager->freeDevice(devicePtr);
    delete[] hostData;
    delete[] resultData;
}

TEST_F(MemoryManagerTest, AsyncTransfers) {
    const int numElements = 500;
    size_t size = numElements * sizeof(float);
    
    // Create CUDA stream
    cudaStream_t stream = memManager->createStream();
    ASSERT_NE(stream, nullptr);
    
    // Allocate pinned host memory
    float* hostData = memManager->allocatePinnedHost(size);
    for (int i = 0; i < numElements; ++i) {
        hostData[i] = static_cast<float>(i);
    }
    
    // Allocate device memory
    float* devicePtr = memManager->allocateDevice(size);
    
    // Async copy to device
    memManager->copyHostToDeviceAsync(devicePtr, hostData, size, stream);
    memManager->synchronizeStream(stream);
    
    // Async copy back
    float* resultData = memManager->allocatePinnedHost(size);
    memManager->copyDeviceToHostAsync(resultData, devicePtr, size, stream);
    memManager->synchronizeStream(stream);
    
    // Verify
    for (int i = 0; i < numElements; ++i) {
        EXPECT_FLOAT_EQ(resultData[i], static_cast<float>(i));
    }
    
    // Cleanup
    memManager->freePinnedHost(hostData);
    memManager->freePinnedHost(resultData);
    memManager->freeDevice(devicePtr);
    memManager->destroyStream(stream);
}

TEST_F(MemoryManagerTest, GPUMemoryInfo) {
    size_t total = memManager->getTotalGPUMemory();
    size_t free = memManager->getFreeGPUMemory();
    
    EXPECT_GT(total, 0);
    EXPECT_GT(free, 0);
    EXPECT_LE(free, total);
    
    std::cout << "\n  Total GPU memory: " << total / (1024*1024) << " MB" << std::endl;
    std::cout << "  Free GPU memory: " << free / (1024*1024) << " MB" << std::endl;
}

TEST_F(MemoryManagerTest, MemoryStatistics) {
    size_t size = 1024 * sizeof(float);
    
    // Reset stats
    memManager->resetStats();
    
    // Allocate some memory
    float* ptr1 = memManager->allocateDevice(size);
    float* ptr2 = memManager->allocateDevice(size * 2);
    
    astro::MemoryStats stats = memManager->getMemoryStats();
    
    EXPECT_EQ(stats.numAllocations, 2);
    EXPECT_GT(stats.totalAllocated, 0);
    EXPECT_GT(stats.currentUsed, 0);
    
    // Free memory
    memManager->freeDevice(ptr1);
    memManager->freeDevice(ptr2);
    
    stats = memManager->getMemoryStats();
    EXPECT_EQ(stats.numDeallocations, 2);
    
    // Print stats
    memManager->printStats();
}
