#ifndef FFT_PROCESSOR_HPP
#define FFT_PROCESSOR_HPP

#include <cufft.h>
#include <cuda_runtime.h>
#include <string>

namespace astro {

enum class FilterType {
    LOWPASS,
    HIGHPASS,
    BANDPASS
};

/**
 * @brief GPU-accelerated FFT processor for image filtering
 */
class FFTProcessor {
public:
    FFTProcessor(int width, int height);
    ~FFTProcessor();
    
    // Delete copy constructor and assignment
    FFTProcessor(const FFTProcessor&) = delete;
    FFTProcessor& operator=(const FFTProcessor&) = delete;
    
    /**
     * @brief Apply frequency domain filter to image
     * @param d_input Device pointer to input image data
     * @param d_output Device pointer to output image data
     * @param filterType Type of filter (lowpass, highpass, bandpass)
     * @param cutoffFreq Cutoff frequency (normalized 0.0-1.0)
     */
    void applyFilter(float* d_input, float* d_output, 
                     FilterType filterType, float cutoffFreq);
    
    /**
     * @brief Get FFT plan size for validation
     */
    int getWidth() const { return width_; }
    int getHeight() const { return height_; }
    
private:
    int width_;
    int height_;
    cufftHandle fftPlanForward_;
    cufftHandle fftPlanInverse_;
    cufftComplex* d_freqData_;
    
    void createFFTPlans();
    void destroyFFTPlans();
    void checkCufftError(cufftResult result, const char* message);
};

} // namespace astro

#endif // FFT_PROCESSOR_HPP
