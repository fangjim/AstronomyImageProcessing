#ifndef FEATURE_EXTRACTOR_HPP
#define FEATURE_EXTRACTOR_HPP

#include "roi_selector.hpp"
#include <string>
#include <vector>

namespace astro {

/**
 * @brief Represents an astronomical feature detected in an image
 */
struct AstronomicalFeature {
    // Location
    int x;              // X coordinate of centroid
    int y;              // Y coordinate of centroid
    
    // Brightness measurements
    float peakBrightness;   // Maximum pixel value in feature
    float totalFlux;        // Sum of all pixel values
    float backgroundFlux;   // Estimated background level
    
    // Shape parameters (from image moments)
    float centroidX;        // Precise X centroid from moments
    float centroidY;        // Precise Y centroid from moments
    float majorAxis;        // Length of major axis
    float minorAxis;        // Length of minor axis
    float ellipticity;      // 1 - (minorAxis/majorAxis)
    float positionAngle;    // Orientation angle (radians)
    
    // Classification
    enum class Type {
        STAR,           // Point source
        GALAXY,         // Extended source
        TRANSIENT,      // Time-variable source
        ARTIFACT,       // Image artifact
        UNKNOWN         // Unclassified
    };
    Type type;
    
    // Quality metrics
    float snr;              // Signal-to-noise ratio
    float sharpness;        // Measure of point-source-ness
};

/**
 * @brief Extracts and analyzes astronomical features from image regions
 */
class FeatureExtractor {
public:
    /**
     * @brief Construct feature extractor for given image dimensions
     * @param imageWidth Width of input images
     * @param imageHeight Height of input images
     */
    FeatureExtractor(int imageWidth, int imageHeight);
    
    ~FeatureExtractor();
    
    /**
     * @brief Extract features from detected ROIs
     * @param data Input image data
     * @param rois Regions of interest to analyze
     * @return Vector of extracted features
     */
    std::vector<AstronomicalFeature> extractFeatures(
        const float* data, 
        const std::vector<ROI>& rois);
    
    /**
     * @brief Classify feature based on morphology
     * @param feature Feature to classify
     * @param data Full image data for context
     */
    void classifyFeature(AstronomicalFeature& feature, const float* data);
    
    /**
     * @brief Export feature catalog to text file
     * @param features Features to export
     * @param filename Output filename
     */
    void exportCatalog(const std::vector<AstronomicalFeature>& features,
                      const std::string& filename);
    
    /**
     * @brief Calculate image moments for shape analysis
     * @param data ROI image data
     * @param width ROI width
     * @param height ROI height
     * @param feature Output feature to populate
     */
    void calculateMoments(const float* data, int width, int height,
                         AstronomicalFeature& feature);
    
private:
    int imageWidth_;
    int imageHeight_;
    
    /**
     * @brief Calculate centroid of a region
     * @param data Image data
     * @param roi Region to analyze
     * @param centroidX Output X centroid
     * @param centroidY Output Y centroid
     */
    void calculateCentroid(const float* data, const ROI& roi,
                          float& centroidX, float& centroidY);
    
    /**
     * @brief Measure total flux in region
     * @param data Image data
     * @param roi Region to measure
     * @param background Background level to subtract
     * @return Total flux
     */
    float measureFlux(const float* data, const ROI& roi, float background);
    
    /**
     * @brief Calculate signal-to-noise ratio
     * @param peakBrightness Peak pixel value
     * @param background Background level
     * @param noise Noise estimate (stddev)
     * @return SNR value
     */
    float calculateSNR(float peakBrightness, float background, float noise);
    
    /**
     * @brief Estimate local background around ROI
     * @param data Image data
     * @param roi Region of interest
     * @param annulusInner Inner radius of background annulus
     * @param annulusOuter Outer radius of background annulus
     * @return Median background value
     */
    float estimateBackground(const float* data, const ROI& roi,
                            int annulusInner, int annulusOuter);
};

} // namespace astro

#endif // FEATURE_EXTRACTOR_HPP
