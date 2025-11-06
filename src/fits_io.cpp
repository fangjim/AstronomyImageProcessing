#include "fits_io.hpp"
#include <iostream>
#include <stdexcept>
#include <cstring>

namespace astro {

// ============================================================================
// FITSReader Implementation
// ============================================================================

FITSReader::FITSReader(const std::string& filename)
    : filename_(filename), fptr_(nullptr), status_(0) {
    openFile();
}

FITSReader::~FITSReader() {
    closeFile();
}

void FITSReader::openFile() {
    fits_open_file(&fptr_, filename_.c_str(), READONLY, &status_);
    handleFitsError("Cannot open FITS file: " + filename_);
}

void FITSReader::closeFile() {
    if (fptr_) {
        int closeStatus = 0;
        fits_close_file(fptr_, &closeStatus);
        fptr_ = nullptr;
    }
}

void FITSReader::handleFitsError(const std::string& message) {
    if (status_ != 0) {
        char err_text[FLEN_STATUS];
        fits_get_errstatus(status_, err_text);
        closeFile();
        throw std::runtime_error(message + " - " + std::string(err_text));
    }
}

std::string FITSReader::readHeaderString(const char* keyword) {
    char value[FLEN_VALUE];
    fits_read_key(fptr_, TSTRING, keyword, value, nullptr, &status_);
    if (status_ == KEY_NO_EXIST) {
        status_ = 0; // Reset status for optional keywords
        return "";
    }
    handleFitsError(std::string("Cannot read header keyword: ") + keyword);
    return std::string(value);
}

float FITSReader::readHeaderFloat(const char* keyword) {
    float value = 0.0f;
    fits_read_key(fptr_, TFLOAT, keyword, &value, nullptr, &status_);
    if (status_ == KEY_NO_EXIST) {
        status_ = 0; // Reset status for optional keywords
        return 0.0f;
    }
    handleFitsError(std::string("Cannot read header keyword: ") + keyword);
    return value;
}

void FITSReader::getDimensions(long& width, long& height) {
    int naxis = 0;
    long naxes[2] = {0, 0};
    
    fits_get_img_dim(fptr_, &naxis, &status_);
    handleFitsError("Cannot get image dimensions");
    
    if (naxis != 2) {
        throw std::runtime_error("Only 2D images are supported");
    }
    
    fits_get_img_size(fptr_, 2, naxes, &status_);
    handleFitsError("Cannot get image size");
    
    width = naxes[0];
    height = naxes[1];
}

FitsMetadata FITSReader::extractMetadata() {
    FitsMetadata metadata;
    
    // Read standard keywords
    metadata.instrument = readHeaderString("INSTRUME");
    metadata.telescope = readHeaderString("TELESCOP");
    metadata.observer = readHeaderString("OBSERVER");
    metadata.date_obs = readHeaderString("DATE-OBS");
    metadata.exposure_time = readHeaderFloat("EXPTIME");
    
    // Read all header cards
    int nkeys = 0;
    fits_get_hdrspace(fptr_, &nkeys, nullptr, &status_);
    
    for (int i = 1; i <= nkeys; ++i) {
        char card[FLEN_CARD];
        fits_read_record(fptr_, i, card, &status_);
        if (status_ == 0) {
            // Store card in additional headers
            std::string cardStr(card);
            if (!cardStr.empty()) {
                size_t eqPos = cardStr.find('=');
                if (eqPos != std::string::npos) {
                    std::string key = cardStr.substr(0, eqPos);
                    // Trim whitespace
                    key.erase(0, key.find_first_not_of(" \t"));
                    key.erase(key.find_last_not_of(" \t") + 1);
                    metadata.additionalHeaders[key] = cardStr;
                }
            }
        }
    }
    status_ = 0; // Reset any errors from reading optional headers
    
    return metadata;
}

FitsImage FITSReader::read() {
    FitsImage image;
    
    // Get dimensions
    getDimensions(image.width, image.height);
    
    // Get bitpix
    fits_get_img_type(fptr_, &image.bitpix, &status_);
    handleFitsError("Cannot get image bitpix");
    
    // Extract metadata
    image.metadata = extractMetadata();
    
    // Allocate and read data
    size_t numPixels = image.width * image.height;
    image.data.resize(numPixels);
    
    long fpixel[2] = {1, 1};
    int anynull = 0;
    
    fits_read_pix(fptr_, TFLOAT, fpixel, numPixels, nullptr,
                  image.data.data(), &anynull, &status_);
    handleFitsError("Cannot read image data");
    
    std::cout << "Read FITS image: " << image.width << "x" 
              << image.height << " pixels" << std::endl;
    if (!image.metadata.instrument.empty()) {
        std::cout << "  Instrument: " << image.metadata.instrument << std::endl;
    }
    if (!image.metadata.telescope.empty()) {
        std::cout << "  Telescope: " << image.metadata.telescope << std::endl;
    }
    
    return image;
}

// ============================================================================
// FITSWriter Implementation
// ============================================================================

FITSWriter::FITSWriter(const std::string& filename)
    : filename_(filename), fptr_(nullptr), status_(0) {
    // Delete existing file
    remove(filename_.c_str());
    createFile();
}

FITSWriter::~FITSWriter() {
    closeFile();
}

void FITSWriter::createFile() {
    fits_create_file(&fptr_, filename_.c_str(), &status_);
    handleFitsError("Cannot create FITS file: " + filename_);
}

void FITSWriter::closeFile() {
    if (fptr_) {
        int closeStatus = 0;
        fits_close_file(fptr_, &closeStatus);
        fptr_ = nullptr;
    }
}

void FITSWriter::handleFitsError(const std::string& message) {
    if (status_ != 0) {
        char err_text[FLEN_STATUS];
        fits_get_errstatus(status_, err_text);
        closeFile();
        throw std::runtime_error(message + " - " + std::string(err_text));
    }
}

void FITSWriter::writeHeaderString(const char* keyword, const std::string& value) {
    if (!value.empty()) {
        fits_write_key(fptr_, TSTRING, keyword, 
                      const_cast<char*>(value.c_str()), nullptr, &status_);
        handleFitsError(std::string("Cannot write header keyword: ") + keyword);
    }
}

void FITSWriter::writeHeaderFloat(const char* keyword, float value) {
    if (value != 0.0f) {
        fits_write_key(fptr_, TFLOAT, keyword, &value, nullptr, &status_);
        handleFitsError(std::string("Cannot write header keyword: ") + keyword);
    }
}

void FITSWriter::writeMetadata(const FitsMetadata& metadata) {
    writeHeaderString("INSTRUME", metadata.instrument);
    writeHeaderString("TELESCOP", metadata.telescope);
    writeHeaderString("OBSERVER", metadata.observer);
    writeHeaderString("DATE-OBS", metadata.date_obs);
    writeHeaderFloat("EXPTIME", metadata.exposure_time);
}

void FITSWriter::write(const FitsImage& image) {
    // Create image HDU
    long naxes[2] = {image.width, image.height};
    fits_create_img(fptr_, FLOAT_IMG, 2, naxes, &status_);
    handleFitsError("Cannot create image HDU");
    
    // Write metadata
    writeMetadata(image.metadata);
    
    // Write image data
    long fpixel[2] = {1, 1};
    fits_write_pix(fptr_, TFLOAT, fpixel, image.data.size(),
                   const_cast<float*>(image.data.data()), &status_);
    handleFitsError("Cannot write image data");
    
    std::cout << "Wrote FITS image: " << filename_ << std::endl;
}

// ============================================================================
// Legacy FitsIO Implementation (for backward compatibility)
// ============================================================================

FitsImage FitsIO::readFits(const std::string& filename) {
    fitsfile* fptr = nullptr;
    int status = 0;
    FitsImage image;
    
    // Open FITS file
    fits_open_file(&fptr, filename.c_str(), READONLY, &status);
    handleFitsError(status, "Cannot open FITS file: " + filename);
    
    // Get image dimensions
    int naxis = 0;
    long naxes[2] = {0, 0};
    
    fits_get_img_dim(fptr, &naxis, &status);
    handleFitsError(status, "Cannot get image dimensions");
    
    if (naxis != 2) {
        fits_close_file(fptr, &status);
        throw std::runtime_error("Only 2D images are supported");
    }
    
    fits_get_img_size(fptr, 2, naxes, &status);
    handleFitsError(status, "Cannot get image size");
    
    image.width = naxes[0];
    image.height = naxes[1];
    
    fits_get_img_type(fptr, &image.bitpix, &status);
    handleFitsError(status, "Cannot get image bitpix");
    
    // Allocate memory and read image data
    size_t numPixels = image.width * image.height;
    image.data.resize(numPixels);
    
    long fpixel[2] = {1, 1};
    int anynull = 0;
    
    fits_read_pix(fptr, TFLOAT, fpixel, numPixels, nullptr,
                  image.data.data(), &anynull, &status);
    handleFitsError(status, "Cannot read image data");
    
    // Close file
    fits_close_file(fptr, &status);
    handleFitsError(status, "Cannot close FITS file");
    
    std::cout << "Read FITS image: " << image.width << "x" 
              << image.height << " pixels" << std::endl;
    
    return image;
}

void FitsIO::writeFits(const std::string& filename, const FitsImage& image) {
    fitsfile* fptr = nullptr;
    int status = 0;
    
    // Delete existing file
    remove(filename.c_str());
    
    // Create new FITS file
    fits_create_file(&fptr, filename.c_str(), &status);
    handleFitsError(status, "Cannot create FITS file: " + filename);
    
    // Create image HDU
    long naxes[2] = {image.width, image.height};
    fits_create_img(fptr, FLOAT_IMG, 2, naxes, &status);
    handleFitsError(status, "Cannot create image HDU");
    
    // Write image data
    long fpixel[2] = {1, 1};
    fits_write_pix(fptr, TFLOAT, fpixel, image.data.size(),
                   const_cast<float*>(image.data.data()), &status);
    handleFitsError(status, "Cannot write image data");
    
    // Close file
    fits_close_file(fptr, &status);
    handleFitsError(status, "Cannot close FITS file");
    
    std::cout << "Wrote FITS image: " << filename << std::endl;
}

void FitsIO::handleFitsError(int status, const std::string& message) {
    if (status != 0) {
        char err_text[FLEN_STATUS];
        fits_get_errstatus(status, err_text);
        throw std::runtime_error(message + " - " + std::string(err_text));
    }
}

} // namespace astro
