#include "bmp.hpp"
#include "watermark.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {
void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

bool samePixel(const Pixel& a, const Pixel& b) {
    return a.blue == b.blue && a.green == b.green && a.red == b.red;
}

void requireSameImage(const ImageBMP& expected, const ImageBMP& actual, const std::string& context) {
    require(expected.getWidth() == actual.getWidth(), context + ": image widths differ");
    require(expected.getHeight() == actual.getHeight(), context + ": image heights differ");
    require(expected.getBitCount() == actual.getBitCount(), context + ": bit counts differ");

    for (int y = 0; y < expected.getHeight(); ++y) {
        for (int x = 0; x < expected.getWidth(); ++x) {
            require(samePixel(expected.getPixel(x, y), actual.getPixel(x, y)), context + ": pixel mismatch at (" + std::to_string(x) + ", " + std::to_string(y) + ")");
        }
    }
}

fs::path testImage(const std::string& filename) {
    return fs::path(TEST_DATA_DIR) / filename;
}

void testBlendPixel() {
    const Pixel black{0, 0, 0};
    const Pixel white{255, 255, 255};
    const Pixel gray = blendPixel(black, white);

    require(gray.blue == 127 && gray.green == 127 && gray.red == 127, "blendPixel: black and white should produce 127 with integer truncation");

    const Pixel source{100, 150, 200};
    require(samePixel(blendPixel(source, source), source), "blendPixel: blending a pixel with itself must not change it");

    const Pixel high{250, 240, 230};
    const Pixel low{20, 40, 60};
    const Pixel mixed = blendPixel(high, low);
    require(mixed.blue == 135 && mixed.green == 140 && mixed.red == 145, "blendPixel: unexpected channel averages");
}

void testLoadAndSave(const std::string& filename) {
    ImageBMP loaded;
    loaded.load(testImage(filename).string());

    require(loaded.getWidth() > 0, filename + ": width must be positive");
    require(loaded.getHeight() > 0, filename + ": height must be positive");
    require(loaded.getBitCount() == 24, filename + ": expected 24-bit BMP");

    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const fs::path output = fs::temp_directory_path() / ("bmp_watermark_save_and_load_" + std::to_string(stamp) + "_" + filename);

    loaded.save(output.string());

    ImageBMP reloaded;
    reloaded.load(output.string());
    requireSameImage(loaded, reloaded, filename + " save and load");

    fs::remove(output);
}

bool testWatermarkPair(const std::string& baseName, const std::string& markName, const std::string resultName = "") {
    ImageBMP base;
    ImageBMP mark;
    ImageBMP result;
    
    base.load(testImage(baseName).string());
    mark.load(testImage(markName).string());
    if (resultName != "") {
        result.load(testImage(resultName).string());
    }

    const ImageBMP originalBase = base;
    const ImageBMP originalMark = mark;

    const bool fits = mark.getWidth() <= base.getWidth() && mark.getHeight() <= base.getHeight();

    if (!fits) {
        bool threw = false;
        try {
            applyWatermark(base, mark);
        }
        catch (const std::exception&) {
            threw = true;
        }
        require(threw, baseName + " + " + markName + ": oversized watermark should be rejected");
        requireSameImage(originalBase, base, "base image must remain unchanged after rejected watermark");
        requireSameImage(originalMark, mark, "watermark image must remain unchanged");
        return false;
    }

    applyWatermark(base, mark);

    for (int y = 0; y < originalBase.getHeight(); ++y) {
        for (int x = 0; x < originalBase.getWidth(); ++x) {
            Pixel expected = result.getPixel(x, y);

            require(samePixel(expected, base.getPixel(x, y)), baseName + " + " + markName + ": unexpected result at (" + std::to_string(x) + ", " + std::to_string(y) + ")");
        }
    }

    requireSameImage(originalMark, mark, "applyWatermark must not modify the watermark");
    return true;
}

void testRejectUnsupportedBmp(const std::string& filename) {
    ImageBMP image;
    bool threw = false;

    try {
        image.load(testImage(filename).string());
    }
    catch (const std::exception&) {
        threw = true;
    }

    require(threw, "4-bit BMP should be rejected");
}

void testExistingImages() {
    const std::vector<std::string> images = {"original.bmp", "watermark.bmp", "expected.bmp"};
    const std::vector<std::string> incorrectImages = {"original2.bmp", "watermark2.bmp"}; 

    for (const auto& filename : images) {
        require(fs::exists(testImage(filename)), "Required test image is missing: " + filename);
        testLoadAndSave(filename);
    }
    
    for (const auto& filename : incorrectImages) {
        require(fs::exists(testImage(filename)), "Required test image is missing: " + filename);
    }

    testWatermarkPair("original.bmp", "watermark.bmp", "expected.bmp");
    testWatermarkPair("watermark.bmp", "original.bmp"); //watermark does not fit
    
    testRejectUnsupportedBmp("original2.bmp");
    testRejectUnsupportedBmp("watermark2.bmp");
    
}
}  // namespace

int main() {
    try {
        testBlendPixel();
        testExistingImages();
        std::cout << "All BMP watermark tests passed.\n";
        return 0;
    }
    catch (const std::exception& error) {
        std::cerr << "TEST FAILURE: " << error.what() << '\n';
        return 1;
    }
}
