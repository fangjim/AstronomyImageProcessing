#include "fits_io.hpp"
#include <gtest/gtest.h>
#include <iostream>
#include <vector>
#include <cmath>

// Test fixture for FITS I/O tests
class FitsIOTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }
    
    void TearDown() override {
        // Cleanup test files
        std::remove("test_output.fits");
        std::remove("test_metadata.fits");
    }
};

TEST_F(FitsIOTest, ReadWriteFits) {
    // Create a synthetic test image
    const int width = 256;
    const int height = 256;
    
    astro::FitsImage testImage;
    testImage.width = width;
    testImage.height = height;
    testImage.bitpix = -32; // Float
    testImage.data.resize(width * height);
    
    // Fill with a simple pattern (gradient)
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            testImage.data[y * width + x] = 
                static_cast<float>(x + y) / (width + height);
        }
    }
    
    // Write FITS file
    astro::FitsIO fitsIO;
    std::string testFile = "test_output.fits";
    fitsIO.writeFits(testFile, testImage);
    
    // Read it back
    astro::FitsImage readImage = fitsIO.readFits(testFile);
    
    // Verify dimensions
    EXPECT_EQ(readImage.width, testImage.width);
    EXPECT_EQ(readImage.height, testImage.height);
    EXPECT_EQ(readImage.data.size(), testImage.data.size());
    
    // Verify data (with tolerance for floating point)
    for (size_t i = 0; i < readImage.data.size(); ++i) {
        EXPECT_NEAR(readImage.data[i], testImage.data[i], 1e-5f);
    }
}

TEST_F(FitsIOTest, FitsDimensions) {
    astro::FitsImage img;
    img.width = 100;
    img.height = 50;
    img.data.resize(100 * 50, 1.0f);
    
    EXPECT_EQ(img.size(), 5000);
}

TEST_F(FitsIOTest, FITSReaderWriter) {
    // Create test image with metadata
    astro::FitsImage testImage;
    testImage.width = 128;
    testImage.height = 128;
    testImage.bitpix = -32;
    testImage.data.resize(128 * 128, 1.0f);
    
    // Set metadata
    testImage.metadata.instrument = "TestInstrument";
    testImage.metadata.telescope = "TestTelescope";
    testImage.metadata.observer = "TestObserver";
    testImage.metadata.date_obs = "2025-11-06";
    testImage.metadata.exposure_time = 10.5f;
    
    // Write using FITSWriter
    std::string testFile = "test_metadata.fits";
    {
        astro::FITSWriter writer(testFile);
        writer.write(testImage);
    }
    
    // Read using FITSReader
    astro::FITSReader reader(testFile);
    astro::FitsImage readImage = reader.read();
    
    // Verify dimensions
    EXPECT_EQ(readImage.width, 128);
    EXPECT_EQ(readImage.height, 128);
    
    // Verify metadata
    EXPECT_EQ(readImage.metadata.instrument, "TestInstrument");
    EXPECT_EQ(readImage.metadata.telescope, "TestTelescope");
    EXPECT_FLOAT_EQ(readImage.metadata.exposure_time, 10.5f);
}

TEST_F(FitsIOTest, HeaderParsing) {
    // Create and write a simple test file
    astro::FitsImage testImage;
    testImage.width = 64;
    testImage.height = 64;
    testImage.data.resize(64 * 64, 0.5f);
    testImage.metadata.instrument = "HeaderTest";
    
    std::string testFile = "test_output.fits";
    astro::FitsIO fitsIO;
    fitsIO.writeFits(testFile, testImage);
    
    // Read back and check header parsing
    astro::FITSReader reader(testFile);
    long width, height;
    reader.getDimensions(width, height);
    
    EXPECT_EQ(width, 64);
    EXPECT_EQ(height, 64);
    
    astro::FitsMetadata metadata = reader.extractMetadata();
    EXPECT_FALSE(metadata.additionalHeaders.empty());
}
