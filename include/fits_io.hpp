#ifndef FITS_IO_HPP
#define FITS_IO_HPP

#include <string>
#include <vector>
#include <memory>
#include <map>
#include <fitsio.h>

namespace astro {

/**
 * @brief FITS header metadata
 */
struct FitsMetadata {
    std::string instrument;
    std::string telescope;
    std::string observer;
    std::string date_obs;
    float exposure_time;
    std::map<std::string, std::string> additionalHeaders;
    
    FitsMetadata() : exposure_time(0.0f) {}
};

/**
 * @brief FITS image data structure
 */
struct FitsImage {
    std::vector<float> data;
    long width;
    long height;
    int bitpix;
    FitsMetadata metadata;
    
    FitsImage() : width(0), height(0), bitpix(0) {}
    
    size_t size() const { return width * height; }
};

/**
 * @brief FITS file reader with header parsing
 */
class FITSReader {
public:
    FITSReader(const std::string& filename);
    ~FITSReader();
    
    // Delete copy constructor and assignment
    FITSReader(const FITSReader&) = delete;
    FITSReader& operator=(const FITSReader&) = delete;
    
    /**
     * @brief Read FITS file with full header parsing
     * @return FitsImage with data and metadata
     */
    FitsImage read();
    
    /**
     * @brief Get image dimensions without reading full data
     */
    void getDimensions(long& width, long& height);
    
    /**
     * @brief Extract metadata from FITS header
     */
    FitsMetadata extractMetadata();
    
private:
    std::string filename_;
    fitsfile* fptr_;
    int status_;
    
    void openFile();
    void closeFile();
    void handleFitsError(const std::string& message);
    std::string readHeaderString(const char* keyword);
    float readHeaderFloat(const char* keyword);
};

/**
 * @brief FITS file writer with metadata support
 */
class FITSWriter {
public:
    FITSWriter(const std::string& filename);
    ~FITSWriter();
    
    // Delete copy constructor and assignment
    FITSWriter(const FITSWriter&) = delete;
    FITSWriter& operator=(const FITSWriter&) = delete;
    
    /**
     * @brief Write FITS image with metadata
     * @param image Image data and metadata
     */
    void write(const FitsImage& image);
    
    /**
     * @brief Write metadata to FITS header
     */
    void writeMetadata(const FitsMetadata& metadata);
    
private:
    std::string filename_;
    fitsfile* fptr_;
    int status_;
    
    void createFile();
    void closeFile();
    void handleFitsError(const std::string& message);
    void writeHeaderString(const char* keyword, const std::string& value);
    void writeHeaderFloat(const char* keyword, float value);
};

/**
 * @brief Legacy FITS I/O handler (for backward compatibility)
 */
class FitsIO {
public:
    FitsIO() = default;
    ~FitsIO() = default;
    
    /**
     * @brief Read FITS file into memory
     * @param filename Path to FITS file
     * @return FitsImage structure with image data
     */
    FitsImage readFits(const std::string& filename);
    
    /**
     * @brief Write FITS file from memory
     * @param filename Output path
     * @param image Image data to write
     */
    void writeFits(const std::string& filename, const FitsImage& image);
    
private:
    void handleFitsError(int status, const std::string& message);
};

} // namespace astro

#endif // FITS_IO_HPP
