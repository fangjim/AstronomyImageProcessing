#include "fft_processor.hpp"
#include <iostream>
#include <stdexcept>
#include <cmath>

namespace astro {

// CUDA kernel for applying frequency domain filter
__global__ void applyFrequencyFilter(cufftComplex* freqData, int width, int height,
                                     FilterType filterType, float cutoffFreq) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;
    
    if (x >= width || y >= height) return;
    
    int idx = y * width + x;
    
    // Calculate normalized frequency
    float fx = (x < width / 2) ? static_cast<float>(x) / width 
                                : static_cast<float>(x - width) / width;
    float fy = (y < height / 2) ? static_cast<float>(y) / height 
                                 : static_cast<float>(y - height) / height;
    
    float freq = sqrtf(fx * fx + fy * fy);
    
    // Apply filter
    float filterValue = 1.0f;
    
    switch (filterType) {
        case FilterType::LOWPASS:
            // Smooth lowpass filter
            if (freq > cutoffFreq) {
                filterValue = expf(-5.0f * (freq - cutoffFreq) / cutoffFreq);
            }
            break;
            
        case FilterType::HIGHPASS:
            // Smooth highpass filter
            if (freq < cutoffFreq) {
                filterValue = 1.0f - expf(-5.0f * freq / cutoffFreq);
            }
            break;
            
        case FilterType::BANDPASS:
            // Bandpass filter centered around cutoffFreq
            float dist = fabsf(freq - cutoffFreq);
            filterValue = expf(-10.0f * dist / cutoffFreq);
            break;
    }
    
    // Apply filter to complex FFT data
    freqData[idx].x *= filterValue;
    freqData[idx].y *= filterValue;
}

FFTProcessor::FFTProcessor(int width, int height)
    : width_(width), height_(height), d_freqData_(nullptr) {
    
    // Allocate frequency domain data
    size_t freqSize = width_ * height_ * sizeof(cufftComplex);
    cudaError_t cudaStatus = cudaMalloc((void**)&d_freqData_, freqSize);
    if (cudaStatus != cudaSuccess) {
        throw std::runtime_error("Failed to allocate FFT frequency data: " +
                                std::string(cudaGetErrorString(cudaStatus)));
    }
    
    createFFTPlans();
    
    std::cout << "FFT Processor initialized for " << width_ << "x" 
              << height_ << " images" << std::endl;
}

FFTProcessor::~FFTProcessor() {
    destroyFFTPlans();
    
    if (d_freqData_) {
        cudaFree(d_freqData_);
    }
}

void FFTProcessor::createFFTPlans() {
    cufftResult result;
    
    // Create forward FFT plan (R2C)
    result = cufftPlan2d(&fftPlanForward_, height_, width_, CUFFT_R2C);
    checkCufftError(result, "Failed to create forward FFT plan");
    
    // Create inverse FFT plan (C2R)
    result = cufftPlan2d(&fftPlanInverse_, height_, width_, CUFFT_C2R);
    checkCufftError(result, "Failed to create inverse FFT plan");
}

void FFTProcessor::destroyFFTPlans() {
    if (fftPlanForward_) {
        cufftDestroy(fftPlanForward_);
    }
    if (fftPlanInverse_) {
        cufftDestroy(fftPlanInverse_);
    }
}

void FFTProcessor::applyFilter(float* d_input, float* d_output,
                               FilterType filterType, float cutoffFreq) {
    // Forward FFT
    cufftResult result = cufftExecR2C(fftPlanForward_, d_input, d_freqData_);
    checkCufftError(result, "Failed to execute forward FFT");
    
    // Apply filter in frequency domain
    dim3 blockSize(16, 16);
    dim3 gridSize((width_ + blockSize.x - 1) / blockSize.x,
                  (height_ + blockSize.y - 1) / blockSize.y);
    
    applyFrequencyFilter<<<gridSize, blockSize>>>(
        d_freqData_, width_, height_, filterType, cutoffFreq);
    
    cudaError_t cudaStatus = cudaGetLastError();
    if (cudaStatus != cudaSuccess) {
        throw std::runtime_error("Filter kernel launch failed: " +
                                std::string(cudaGetErrorString(cudaStatus)));
    }
    
    cudaStatus = cudaDeviceSynchronize();
    if (cudaStatus != cudaSuccess) {
        throw std::runtime_error("Filter kernel synchronization failed: " +
                                std::string(cudaGetErrorString(cudaStatus)));
    }
    
    // Inverse FFT
    result = cufftExecC2R(fftPlanInverse_, d_freqData_, d_output);
    checkCufftError(result, "Failed to execute inverse FFT");
    
    // Normalize output (cuFFT doesn't normalize)
    float scale = 1.0f / (width_ * height_);
    int numPixels = width_ * height_;
    
    // Simple normalization kernel
    int threadsPerBlock = 256;
    int blocksPerGrid = (numPixels + threadsPerBlock - 1) / threadsPerBlock;
    
    // Launch normalization kernel
    auto normalizeKernel = [=] __device__ (float* data, int n, float scale) {
        int idx = blockIdx.x * blockDim.x + threadIdx.x;
        if (idx < n) {
            data[idx] *= scale;
        }
    };
    
    // We need to use a proper kernel, so let's create it inline
    struct NormalizeHelper {
        static __global__ void normalize(float* data, int n, float scale) {
            int idx = blockIdx.x * blockDim.x + threadIdx.x;
            if (idx < n) {
                data[idx] *= scale;
            }
        }
    };
    
    NormalizeHelper::normalize<<<blocksPerGrid, threadsPerBlock>>>(
        d_output, numPixels, scale);
    
    cudaStatus = cudaDeviceSynchronize();
    if (cudaStatus != cudaSuccess) {
        throw std::runtime_error("Normalization failed: " +
                                std::string(cudaGetErrorString(cudaStatus)));
    }
}

void FFTProcessor::checkCufftError(cufftResult result, const char* message) {
    if (result != CUFFT_SUCCESS) {
        std::string error = message;
        error += " (cuFFT error code: " + std::to_string(result) + ")";
        throw std::runtime_error(error);
    }
}

} // namespace astro
