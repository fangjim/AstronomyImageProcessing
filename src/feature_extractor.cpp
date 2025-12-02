#include "feature_extractor.hpp"
#include "preprocessing.hpp"
#include <cmath>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <iomanip>

namespace astro {

FeatureExtractor::FeatureExtractor(int imageWidth, int imageHeight)
    : imageWidth_(imageWidth), imageHeight_(imageHeight) {
    std::cout << "Feature Extractor initialized for " << imageWidth_ << "x" 
              << imageHeight_ << " images" << std::endl;
}

FeatureExtractor::~FeatureExtractor() {
}

std::vector<AstronomicalFeature> FeatureExtractor::extractFeatures(
    const float* data, 
    const std::vector<ROI>& rois) {
    
    std::vector<AstronomicalFeature> features;
    features.reserve(rois.size());
    
    std::cout << "Extracting features from " << rois.size() << " ROIs..." << std::endl;
    
    for (const auto& roi : rois) {
        AstronomicalFeature feature;
        
        // Basic position
        feature.x = roi.x + roi.width / 2;
        feature.y = roi.y + roi.height / 2;
        
        // Centroid calculation
        calculateCentroid(data, roi, feature.centroidX, feature.centroidY);
        
        // Find peak brightness
        feature.peakBrightness = 0.0f;
        for (int y = roi.y; y < roi.y + roi.height; ++y) {
            for (int x = roi.x; x < roi.x + roi.width; ++x) {
                int idx = y * imageWidth_ + x;
                feature.peakBrightness = std::max(feature.peakBrightness, data[idx]);
            }
        }
        
        // Estimate background using annulus
        feature.backgroundFlux = estimateBackground(data, roi, 5, 10);
        
        // Measure total flux
        feature.totalFlux = measureFlux(data, roi, feature.backgroundFlux);
        
        // Calculate SNR
        feature.snr = calculateSNR(feature.peakBrightness, 
                                   feature.backgroundFlux, 
                                   roi.variance);
        
        // Extract ROI data for moment calculation
        std::vector<float> roiData(roi.width * roi.height);
        for (int y = 0; y < roi.height; ++y) {
            for (int x = 0; x < roi.width; ++x) {
                int srcIdx = (roi.y + y) * imageWidth_ + (roi.x + x);
                int dstIdx = y * roi.width + x;
                roiData[dstIdx] = data[srcIdx];
            }
        }
        
        // Calculate shape parameters from moments
        calculateMoments(roiData.data(), roi.width, roi.height, feature);
        
        // Classify the feature
        classifyFeature(feature, data);
        
        features.push_back(feature);
    }
    
    std::cout << "Extracted " << features.size() << " features" << std::endl;
    return features;
}

void FeatureExtractor::calculateCentroid(const float* data, const ROI& roi,
                                        float& centroidX, float& centroidY) {
    float sumX = 0.0f, sumY = 0.0f, sumFlux = 0.0f;
    
    for (int y = roi.y; y < roi.y + roi.height; ++y) {
        for (int x = roi.x; x < roi.x + roi.width; ++x) {
            int idx = y * imageWidth_ + x;
            float flux = data[idx];
            sumX += x * flux;
            sumY += y * flux;
            sumFlux += flux;
        }
    }
    
    if (sumFlux > 0) {
        centroidX = sumX / sumFlux;
        centroidY = sumY / sumFlux;
    } else {
        centroidX = roi.x + roi.width / 2.0f;
        centroidY = roi.y + roi.height / 2.0f;
    }
}

float FeatureExtractor::measureFlux(const float* data, const ROI& roi, 
                                    float background) {
    float totalFlux = 0.0f;
    
    for (int y = roi.y; y < roi.y + roi.height; ++y) {
        for (int x = roi.x; x < roi.x + roi.width; ++x) {
            int idx = y * imageWidth_ + x;
            totalFlux += (data[idx] - background);
        }
    }
    
    return totalFlux;
}

float FeatureExtractor::calculateSNR(float peakBrightness, float background, 
                                     float noise) {
    if (noise <= 0) return 0.0f;
    return (peakBrightness - background) / noise;
}

float FeatureExtractor::estimateBackground(const float* data, const ROI& roi,
                                           int annulusInner, int annulusOuter) {
    std::vector<float> backgroundPixels;
    
    // Calculate center of ROI
    int centerX = roi.x + roi.width / 2;
    int centerY = roi.y + roi.height / 2;
    
    // Sample pixels in annulus around ROI
    for (int y = std::max(0, centerY - annulusOuter);
         y < std::min(imageHeight_, centerY + annulusOuter); ++y) {
        for (int x = std::max(0, centerX - annulusOuter);
             x < std::min(imageWidth_, centerX + annulusOuter); ++x) {
            
            float dx = x - centerX;
            float dy = y - centerY;
            float dist = std::sqrt(dx*dx + dy*dy);
            
            // Check if in annulus
            if (dist >= annulusInner && dist <= annulusOuter) {
                int idx = y * imageWidth_ + x;
                backgroundPixels.push_back(data[idx]);
            }
        }
    }
    
    // Return median of background pixels
    if (backgroundPixels.empty()) return 0.0f;
    
    std::sort(backgroundPixels.begin(), backgroundPixels.end());
    return backgroundPixels[backgroundPixels.size() / 2];
}

void FeatureExtractor::calculateMoments(const float* data, int width, int height,
                                       AstronomicalFeature& feature) {
    // Calculate second moments for shape analysis
    float m00 = 0.0f, m10 = 0.0f, m01 = 0.0f;
    float m20 = 0.0f, m11 = 0.0f, m02 = 0.0f;
    
    // First moments (centroid in ROI coordinates)
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int idx = y * width + x;
            float flux = data[idx];
            m00 += flux;
            m10 += x * flux;
            m01 += y * flux;
        }
    }
    
    if (m00 == 0) {
        feature.majorAxis = 0.0f;
        feature.minorAxis = 0.0f;
        feature.ellipticity = 0.0f;
        feature.positionAngle = 0.0f;
        feature.sharpness = 0.0f;
        return;
    }
    
    float xc = m10 / m00;
    float yc = m01 / m00;
    
    // Second central moments
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int idx = y * width + x;
            float flux = data[idx];
            float dx = x - xc;
            float dy = y - yc;
            m20 += dx * dx * flux;
            m11 += dx * dy * flux;
            m02 += dy * dy * flux;
        }
    }
    
    m20 /= m00;
    m11 /= m00;
    m02 /= m00;
    
    // Calculate eigenvalues of moment matrix
    float trace = m20 + m02;
    float det = m20 * m02 - m11 * m11;
    float discriminant = trace * trace - 4 * det;
    
    if (discriminant < 0) discriminant = 0;
    
    float lambda1 = (trace + std::sqrt(discriminant)) / 2.0f;
    float lambda2 = (trace - std::sqrt(discriminant)) / 2.0f;
    
    // Major and minor axes (2*sqrt(eigenvalue))
    feature.majorAxis = 2.0f * std::sqrt(std::max(0.0f, lambda1));
    feature.minorAxis = 2.0f * std::sqrt(std::max(0.0f, lambda2));
    
    // Ellipticity
    if (feature.majorAxis > 0) {
        feature.ellipticity = 1.0f - (feature.minorAxis / feature.majorAxis);
    } else {
        feature.ellipticity = 0.0f;
    }
    
    // Position angle
    feature.positionAngle = 0.5f * std::atan2(2.0f * m11, m20 - m02);
    
    // Sharpness (ratio of peak to total flux - higher for stars)
    float peakFlux = 0.0f;
    for (int i = 0; i < width * height; ++i) {
        peakFlux = std::max(peakFlux, data[i]);
    }
    feature.sharpness = peakFlux / (m00 / (width * height));
}

void FeatureExtractor::classifyFeature(AstronomicalFeature& feature, 
                                      const float* data) {
    // Classification based on morphology and photometry
    
    // Low SNR = noise/artifacts
    if (feature.snr < 3.0f) {
        feature.type = AstronomicalFeature::Type::ARTIFACT;
        return;
    }
    
    // Stars: compact, circular, concentrated flux
    // - Small (< 3.5 pixels major axis)
    // - Nearly circular (ellipticity < 0.35)
    // - Reasonable sharpness (> 1.15)
    if (feature.majorAxis < 3.5f && 
        feature.ellipticity < 0.35f && 
        feature.sharpness > 1.15f) {
        feature.type = AstronomicalFeature::Type::STAR;
    }
    // Galaxies/Nebulae: extended sources
    // - Larger (> 5 pixels)
    // - Can be elongated or round
    // - Moderate sharpness
    else if (feature.majorAxis > 5.0f) {
        feature.type = AstronomicalFeature::Type::GALAXY;
    }
    // Transients: medium-sized, exceptionally bright and high SNR
    // - Medium size (3-5 pixels)
    // - Very high SNR (> 18)
    // - Exceptionally bright
    else if (feature.snr > 18.0f && 
             feature.majorAxis >= 3.0f && 
             feature.majorAxis <= 5.0f &&
             feature.peakBrightness > feature.backgroundFlux * 10.0f) {
        feature.type = AstronomicalFeature::Type::TRANSIENT;
    }
    // Medium-sized objects (3.5-5 pixels)
    // Could be faint stars, compact regions, or bright knots
    else if (feature.majorAxis >= 3.5f && feature.majorAxis <= 5.0f) {
        // High SNR and fairly circular = probable transient or bright star
        if (feature.snr > 12.0f && feature.ellipticity < 0.25f) {
            feature.type = AstronomicalFeature::Type::TRANSIENT;
        }
        // Moderate properties = compact galaxy/nebula region
        else if (feature.sharpness > 1.25f) {
            feature.type = AstronomicalFeature::Type::GALAXY;
        }
        else {
            feature.type = AstronomicalFeature::Type::UNKNOWN;
        }
    }
    // Remaining small objects with good SNR = likely stars
    else if (feature.snr > 8.0f && feature.majorAxis < 3.5f) {
        feature.type = AstronomicalFeature::Type::STAR;
    }
    // Everything else
    else {
        feature.type = AstronomicalFeature::Type::UNKNOWN;
    }
}

void FeatureExtractor::exportCatalog(
    const std::vector<AstronomicalFeature>& features,
    const std::string& filename) {
    
    std::ofstream outfile(filename);
    if (!outfile.is_open()) {
        std::cerr << "Error: Could not open " << filename << " for writing" << std::endl;
        return;
    }
    
    // Write header
    outfile << "# Astronomical Feature Catalog\n";
    outfile << "# Columns:\n";
    outfile << "#  1. X position (pixels)\n";
    outfile << "#  2. Y position (pixels)\n";
    outfile << "#  3. Centroid X (precise, pixels)\n";
    outfile << "#  4. Centroid Y (precise, pixels)\n";
    outfile << "#  5. Peak brightness\n";
    outfile << "#  6. Total flux\n";
    outfile << "#  7. Background flux\n";
    outfile << "#  8. Major axis (pixels)\n";
    outfile << "#  9. Minor axis (pixels)\n";
    outfile << "# 10. Ellipticity\n";
    outfile << "# 11. Position angle (radians)\n";
    outfile << "# 12. Signal-to-noise ratio\n";
    outfile << "# 13. Sharpness\n";
    outfile << "# 14. Type (0=Star, 1=Galaxy, 2=Transient, 3=Artifact, 4=Unknown)\n";
    outfile << "#\n";
    outfile << std::fixed << std::setprecision(4);
    
    // Write data
    for (const auto& feature : features) {
        outfile << feature.x << " "
                << feature.y << " "
                << feature.centroidX << " "
                << feature.centroidY << " "
                << feature.peakBrightness << " "
                << feature.totalFlux << " "
                << feature.backgroundFlux << " "
                << feature.majorAxis << " "
                << feature.minorAxis << " "
                << feature.ellipticity << " "
                << feature.positionAngle << " "
                << feature.snr << " "
                << feature.sharpness << " "
                << static_cast<int>(feature.type) << "\n";
    }
    
    outfile.close();
    std::cout << "Exported " << features.size() << " features to " 
              << filename << std::endl;
}

} // namespace astro
