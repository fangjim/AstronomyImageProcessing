#include "roi_selector.hpp"
#include "preprocessing.hpp"
#include <cmath>
#include <algorithm>
#include <iostream>
#include <queue>

namespace astro {

ROISelector::ROISelector(int imageWidth, int imageHeight)
    : imageWidth_(imageWidth), imageHeight_(imageHeight) {
    std::cout << "ROI Selector initialized for " << imageWidth_ << "x" 
              << imageHeight_ << " images" << std::endl;
}

ROISelector::~ROISelector() {
}

std::vector<ROI> ROISelector::detectBrightRegions(const float* data, float threshold) {
    std::vector<ROI> regions;
    
    // Calculate image statistics
    float mean, stddev;
    Preprocessing::calculateStatistics(data, 
                                      imageWidth_ * imageHeight_, 
                                      mean, stddev);
    
    float brightThreshold = mean + threshold * stddev;
    std::cout << "  Image mean: " << mean << ", stddev: " << stddev << std::endl;
    std::cout << "  Detecting regions brighter than " << brightThreshold 
              << " (mean + " << threshold << "*sigma)" << std::endl;
    
    // Track visited pixels for connected component analysis
    std::vector<bool> visited(imageWidth_ * imageHeight_, false);
    
    // Scan image for bright pixels
    for (int y = 0; y < imageHeight_; ++y) {
        for (int x = 0; x < imageWidth_; ++x) {
            int idx = y * imageWidth_ + x;
            
            // Skip if already visited or below threshold
            if (visited[idx] || data[idx] < brightThreshold) {
                continue;
            }
            
            // Found a bright pixel - grow the region
            ROI roi = growRegion(data, visited, x, y, brightThreshold);
            
            // Filter out tiny regions (likely noise)
            if (roi.width * roi.height >= 9) {  // At least 3×3 pixels
                regions.push_back(roi);
            }
        }
    }
    
    std::cout << "  Found " << regions.size() << " bright regions" << std::endl;
    
    // Sort regions by brightness (descending)
    std::sort(regions.begin(), regions.end(), 
              [](const ROI& a, const ROI& b) {
                  return a.brightness > b.brightness;
              });
    
    return regions;
}

ROI ROISelector::growRegion(const float* data, std::vector<bool>& visited,
                            int startX, int startY, float threshold) {
    // Use flood fill to find connected bright pixels
    std::queue<std::pair<int, int>> queue;
    queue.push({startX, startY});
    
    int minX = startX, maxX = startX;
    int minY = startY, maxY = startY;
    float totalBrightness = 0.0f;
    float totalVariance = 0.0f;
    int pixelCount = 0;
    
    while (!queue.empty()) {
        int x = queue.front().first;
        int y = queue.front().second;
        queue.pop();
        
        // Check bounds
        if (x < 0 || x >= imageWidth_ || y < 0 || y >= imageHeight_) {
            continue;
        }
        
        int idx = y * imageWidth_ + x;
        
        // Skip if already visited or below threshold
        if (visited[idx] || data[idx] < threshold) {
            continue;
        }
        
        // Mark as visited
        visited[idx] = true;
        totalBrightness += data[idx];
        pixelCount++;
        
        // Update bounding box
        minX = std::min(minX, x);
        maxX = std::max(maxX, x);
        minY = std::min(minY, y);
        maxY = std::max(maxY, y);
        
        // Add 4-connected neighbors to queue
        queue.push({x - 1, y});
        queue.push({x + 1, y});
        queue.push({x, y - 1});
        queue.push({x, y + 1});
    }
    
    // Calculate variance
    float avgBrightness = totalBrightness / pixelCount;
    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {
            int idx = y * imageWidth_ + x;
            if (visited[idx] && data[idx] >= threshold) {
                float diff = data[idx] - avgBrightness;
                totalVariance += diff * diff;
            }
        }
    }
    
    ROI roi;
    roi.x = minX;
    roi.y = minY;
    roi.width = maxX - minX + 1;
    roi.height = maxY - minY + 1;
    roi.brightness = avgBrightness;
    roi.variance = (pixelCount > 0) ? std::sqrt(totalVariance / pixelCount) : 0.0f;
    
    return roi;
}

std::vector<float> ROISelector::extractROI(const float* data, const ROI& roi) const {
    std::vector<float> roiData(roi.width * roi.height);
    
    for (int y = 0; y < roi.height; ++y) {
        for (int x = 0; x < roi.width; ++x) {
            int srcIdx = (roi.y + y) * imageWidth_ + (roi.x + x);
            int dstIdx = y * roi.width + x;
            roiData[dstIdx] = data[srcIdx];
        }
    }
    
    return roiData;
}

void ROISelector::analyzeROI(const float* data, const ROI& roi, 
                            float& mean, float& stddev) const {
    float sum = 0.0f;
    int count = roi.width * roi.height;
    
    // Calculate mean
    for (int y = roi.y; y < roi.y + roi.height; ++y) {
        for (int x = roi.x; x < roi.x + roi.width; ++x) {
            int idx = y * imageWidth_ + x;
            sum += data[idx];
        }
    }
    mean = sum / count;
    
    // Calculate standard deviation
    float variance = 0.0f;
    for (int y = roi.y; y < roi.y + roi.height; ++y) {
        for (int x = roi.x; x < roi.x + roi.width; ++x) {
            int idx = y * imageWidth_ + x;
            float diff = data[idx] - mean;
            variance += diff * diff;
        }
    }
    stddev = std::sqrt(variance / count);
}

} // namespace astro
