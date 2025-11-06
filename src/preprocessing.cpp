#include "preprocessing.hpp"
#include <algorithm>
#include <cmath>
#include <numeric>

namespace astro {

void Preprocessing::normalizeImage(float* data, size_t size) {
    if (size == 0) return;
    
    // Find min and max
    float minVal = *std::min_element(data, data + size);
    float maxVal = *std::max_element(data, data + size);
    
    float range = maxVal - minVal;
    if (range < 1e-6f) {
        // Avoid division by zero
        std::fill(data, data + size, 0.5f);
        return;
    }
    
    // Normalize to [0, 1]
    for (size_t i = 0; i < size; ++i) {
        data[i] = (data[i] - minVal) / range;
    }
}

void Preprocessing::calculateStatistics(const float* data, size_t size,
                                       float& mean, float& stddev) {
    if (size == 0) {
        mean = 0.0f;
        stddev = 0.0f;
        return;
    }
    
    // Calculate mean
    double sum = 0.0;
    for (size_t i = 0; i < size; ++i) {
        sum += data[i];
    }
    mean = static_cast<float>(sum / size);
    
    // Calculate standard deviation
    double variance = 0.0;
    for (size_t i = 0; i < size; ++i) {
        double diff = data[i] - mean;
        variance += diff * diff;
    }
    stddev = static_cast<float>(std::sqrt(variance / size));
}

void Preprocessing::removeHotPixels(float* data, int width, int height,
                                   float threshold) {
    float mean, stddev;
    size_t size = width * height;
    
    calculateStatistics(data, size, mean, stddev);
    
    float upperLimit = mean + threshold * stddev;
    float lowerLimit = mean - threshold * stddev;
    
    // Replace outliers with local median
    for (int y = 1; y < height - 1; ++y) {
        for (int x = 1; x < width - 1; ++x) {
            int idx = y * width + x;
            float value = data[idx];
            
            if (value > upperLimit || value < lowerLimit) {
                // Calculate median of 3x3 neighborhood
                std::vector<float> neighbors;
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dx = -1; dx <= 1; ++dx) {
                        if (dx == 0 && dy == 0) continue;
                        neighbors.push_back(data[(y + dy) * width + (x + dx)]);
                    }
                }
                
                std::nth_element(neighbors.begin(), 
                               neighbors.begin() + neighbors.size() / 2,
                               neighbors.end());
                data[idx] = neighbors[neighbors.size() / 2];
            }
        }
    }
}

} // namespace astro
