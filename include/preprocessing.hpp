#ifndef PREPROCESSING_HPP
#define PREPROCESSING_HPP

#include <vector>
#include <cstddef>  // for size_t

namespace astro {

/**
 * @brief CPU-based preprocessing utilities
 */
class Preprocessing {
public:
    /**
     * @brief Normalize image data to [0, 1] range
     * @param data Image data
     * @param size Number of pixels
     */
    static void normalizeImage(float* data, size_t size);
    
    /**
     * @brief Calculate basic statistics
     * @param data Image data
     * @param size Number of pixels
     * @param mean Output mean value
     * @param stddev Output standard deviation
     */
    static void calculateStatistics(const float* data, size_t size,
                                    float& mean, float& stddev);
    
    /**
     * @brief Remove hot pixels (outliers)
     * @param data Image data
     * @param width Image width
     * @param height Image height
     * @param threshold Number of standard deviations for outlier detection
     */
    static void removeHotPixels(float* data, int width, int height, 
                               float threshold = 5.0f);
};

} // namespace astro

#endif // PREPROCESSING_HPP
