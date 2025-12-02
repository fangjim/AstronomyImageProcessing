#include "fits_io.hpp"
#include "memory_manager.hpp"
#include "fft_processor.hpp"
#include "preprocessing.hpp"
#include "roi_selector.hpp"
#include "feature_extractor.hpp"
#include <iostream>
#include <string>
#include <chrono>

void printUsage(const char* progName) {
    std::cout << "Usage: " << progName << " <input.fits> <output.fits> [options]\n"
              << "\nOptions:\n"
              << "  --filter <type>     Filter type: lowpass, highpass, bandpass (default: lowpass)\n"
              << "  --cutoff <freq>     Cutoff frequency (0.0-1.0, default: 0.1)\n"
              << "  --roi               Enable ROI detection and feature extraction\n"
              << "  --threshold <val>   ROI detection threshold in sigma (default: 5.0)\n"
              << "  --catalog <file>    Feature catalog output file (default: features.txt)\n"
              << "  --help              Show this help message\n"
              << std::endl;
}

int main(int argc, char* argv[]) {
    try {
        // Parse command line arguments
        if (argc < 3) {
            printUsage(argv[0]);
            return 1;
        }
        
        std::string inputFile = argv[1];
        std::string outputFile = argv[2];
        
        astro::FilterType filterType = astro::FilterType::LOWPASS;
        float cutoffFreq = 0.1f;
        bool enableROI = false;
        float roiThreshold = 5.0f;
        std::string catalogFile = "features.txt";
        
        // Parse optional arguments
        for (int i = 3; i < argc; ++i) {
            std::string arg = argv[i];
            
            if (arg == "--help") {
                printUsage(argv[0]);
                return 0;
            }
            else if (arg == "--filter" && i + 1 < argc) {
                std::string filterStr = argv[++i];
                if (filterStr == "lowpass") {
                    filterType = astro::FilterType::LOWPASS;
                } else if (filterStr == "highpass") {
                    filterType = astro::FilterType::HIGHPASS;
                } else if (filterStr == "bandpass") {
                    filterType = astro::FilterType::BANDPASS;
                } else {
                    std::cerr << "Unknown filter type: " << filterStr << std::endl;
                    return 1;
                }
            }
            else if (arg == "--cutoff" && i + 1 < argc) {
                cutoffFreq = std::stof(argv[++i]);
                if (cutoffFreq < 0.0f || cutoffFreq > 1.0f) {
                    std::cerr << "Cutoff frequency must be between 0.0 and 1.0" << std::endl;
                    return 1;
                }
            }
            else if (arg == "--roi") {
                enableROI = true;
            }
            else if (arg == "--threshold" && i + 1 < argc) {
                roiThreshold = std::stof(argv[++i]);
            }
            else if (arg == "--catalog" && i + 1 < argc) {
                catalogFile = argv[++i];
            }
        }
        
        std::cout << "=== Astronomy Image Processing Pipeline ===" << std::endl;
        std::cout << "Input: " << inputFile << std::endl;
        std::cout << "Output: " << outputFile << std::endl;
        
        auto totalStartTime = std::chrono::high_resolution_clock::now();
        
        // Step 1: Read FITS file with header parsing
        std::cout << "\n[1/7] Reading FITS file..." << std::endl;
        auto startTime = std::chrono::high_resolution_clock::now();
        
        astro::FITSReader reader(inputFile);
        astro::FitsImage image = reader.read();
        
        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
        std::cout << "  Time: " << duration.count() << " ms" << std::endl;
        
        // Step 2: CPU preprocessing
        std::cout << "\n[2/7] CPU preprocessing..." << std::endl;
        startTime = std::chrono::high_resolution_clock::now();
        
        float mean, stddev;
        astro::Preprocessing::calculateStatistics(image.data.data(), 
                                                  image.data.size(), 
                                                  mean, stddev);
        std::cout << "  Image statistics - Mean: " << mean << ", StdDev: " << stddev << std::endl;
        
        // Remove hot pixels
        astro::Preprocessing::removeHotPixels(image.data.data(), 
                                             image.width, image.height);
        
        endTime = std::chrono::high_resolution_clock::now();
        duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
        std::cout << "  Time: " << duration.count() << " ms" << std::endl;
        
        // Step 3: Initialize GPU memory manager
        std::cout << "\n[3/7] Initializing GPU..." << std::endl;
        astro::MemoryManager memManager;
        
        size_t imageSize = image.data.size() * sizeof(float);
        std::cout << "  Image size: " << imageSize / (1024*1024) << " MB" << std::endl;
        std::cout << "  Free GPU memory: " << memManager.getFreeGPUMemory() / (1024*1024) 
                  << " MB" << std::endl;
        
        // Step 4: Create CUDA stream for async operations
        std::cout << "\n[4/7] Creating CUDA stream..." << std::endl;
        cudaStream_t stream = memManager.createStream();
        
        // Step 5: Transfer data to GPU
        std::cout << "\n[5/7] Transferring data to GPU..." << std::endl;
        startTime = std::chrono::high_resolution_clock::now();
        
        float* d_input = memManager.allocateDevice(imageSize);
        float* d_output = memManager.allocateDevice(imageSize);
        
        memManager.copyHostToDeviceAsync(d_input, image.data.data(), imageSize, stream);
        memManager.synchronizeStream(stream);
        
        endTime = std::chrono::high_resolution_clock::now();
        duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
        std::cout << "  Time: " << duration.count() << " ms" << std::endl;
        
        // Step 6: Apply FFT filter on GPU
        std::cout << "\n[6/7] Applying FFT filter on GPU..." << std::endl;
        startTime = std::chrono::high_resolution_clock::now();
        std::string filterName;
        switch (filterType) {
            case astro::FilterType::LOWPASS: filterName = "lowpass"; break;
            case astro::FilterType::HIGHPASS: filterName = "highpass"; break;
            case astro::FilterType::BANDPASS: filterName = "bandpass"; break;
        }
        std::cout << "  Filter: " << filterName << ", Cutoff: " << cutoffFreq << std::endl;
        
        astro::FFTProcessor fftProcessor(image.width, image.height);
        fftProcessor.applyFilter(d_input, d_output, filterType, cutoffFreq);
        
        endTime = std::chrono::high_resolution_clock::now();
        duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
        std::cout << "  Time: " << duration.count() << " ms" << std::endl;
        
        // Step 7: Transfer data back and write output
        std::cout << "\n[7/7] Transferring results and writing output..." << std::endl;
        startTime = std::chrono::high_resolution_clock::now();
        
        memManager.copyDeviceToHostAsync(image.data.data(), d_output, imageSize, stream);
        memManager.synchronizeStream(stream);
        
        // Cleanup GPU memory and stream
        memManager.freeDevice(d_input);
        memManager.freeDevice(d_output);
        memManager.destroyStream(stream);
        
        endTime = std::chrono::high_resolution_clock::now();
        duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
        std::cout << "  Time: " << duration.count() << " ms" << std::endl;
        
        // Optional: ROI detection and feature extraction
        if (enableROI) {
            std::cout << "\n[OPTIONAL] ROI Detection and Feature Extraction..." << std::endl;
            startTime = std::chrono::high_resolution_clock::now();
            
            // Detect regions of interest
            astro::ROISelector roiSelector(image.width, image.height);
            std::vector<astro::ROI> rois = roiSelector.detectBrightRegions(
                image.data.data(), roiThreshold);
            
            std::cout << "  Detected " << rois.size() << " regions of interest" << std::endl;
            
            // Extract features from ROIs
            astro::FeatureExtractor featureExtractor(image.width, image.height);
            std::vector<astro::AstronomicalFeature> features = 
                featureExtractor.extractFeatures(image.data.data(), rois);
            
            // Export feature catalog
            featureExtractor.exportCatalog(features, catalogFile);
            
            endTime = std::chrono::high_resolution_clock::now();
            duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
            std::cout << "  Time: " << duration.count() << " ms" << std::endl;
        }
        
        // Write output FITS file with metadata
        astro::FITSWriter writer(outputFile);
        writer.write(image);
        
        auto totalEndTime = std::chrono::high_resolution_clock::now();
        auto totalDuration = std::chrono::duration_cast<std::chrono::milliseconds>(
            totalEndTime - totalStartTime);
        
        std::cout << "\n=== Processing Complete ===" << std::endl;
        std::cout << "Total time: " << totalDuration.count() << " ms" << std::endl;
        std::cout << "Throughput: " << (image.width * image.height) / (totalDuration.count() * 1000.0) 
                  << " Mpixels/sec" << std::endl;
        
        // Print memory statistics
        std::cout << std::endl;
        memManager.printStats();
        
        std::cout << "\nOutput saved to: " << outputFile << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
