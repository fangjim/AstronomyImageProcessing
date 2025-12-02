#ifndef ROI_SELECTOR_HPP
#define ROI_SELECTOR_HPP

#include <vector>
#include <string>

namespace astro {

/**
 * @brief Region of Interest structure
 */
struct ROI {
    int x;              // Top-left x coordinate
    int y;              // Top-left y coordinate
    int width;          // ROI width in pixels
    int height;         // ROI height in pixels
    float brightness;   // Average brightness in ROI
    float variance;     // Variance (for detecting features)
    
    ROI() : x(0), y(0), width(0), height(0), brightness(0.0f), variance(0.0f) {}
};

/**
 * @brief Region of Interest selector for astronomical images
 * 
 * Detects bright regions in astronomical images that may contain
 * interesting features like stars, galaxies, or transient events.
 */
class ROISelector {
public:
    ROISelector(int imageWidth, int imageHeight);
    ~ROISelector();
    
    /**
     * @brief Automatically detect bright regions in image
     * @param data Image data array
     * @param threshold Brightness threshold in units of standard deviation
     * @return Vector of detected ROIs
     */
    std::vector<ROI> detectBrightRegions(const float* data, float threshold);
    
    /**
     * @brief Extract ROI data from full image
     * @param data Full image data
     * @param roi Region to extract
     * @return Extracted pixel data
     */
    std::vector<float> extractROI(const float* data, const ROI& roi) const;
    
    /**
     * @brief Analyze statistics within an ROI
     * @param data Image data
     * @param roi Region to analyze
     * @param mean Output mean value
     * @param stddev Output standard deviation
     */
    void analyzeROI(const float* data, const ROI& roi, 
                   float& mean, float& stddev) const;
    
private:
    int imageWidth_;
    int imageHeight_;
    
    /**
     * @brief Grow a region from a seed point using flood fill
     * @param data Image data
     * @param visited Visited pixel tracker
     * @param startX Starting x coordinate
     * @param startY Starting y coordinate
     * @param threshold Brightness threshold
     * @return Grown ROI
     */
    ROI growRegion(const float* data, std::vector<bool>& visited,
                   int startX, int startY, float threshold);
};

} // namespace astro

#endif // ROI_SELECTOR_HPP
