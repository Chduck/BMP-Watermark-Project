#include "bmp.hpp"
#include "watermark.hpp"

#include <exception>
#include <iostream>

namespace {
void printUsage(const char* program) {
    std::cerr << "Usage: " << program << " <original.bmp> <watermark.bmp> <output.bmp>\n";
}
}  // namespace

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printUsage(argv[0]);
        return 1;
    }

    try {
        ImageBMP original;
        ImageBMP watermark;

        std::cout << "Loading original image: " << argv[1] << std::endl;
        original.load(argv[1]);

        std::cout << "Loading watermark: " << argv[2] << std::endl;
        watermark.load(argv[2]);

        std::cout << "Applying watermark..." << std::endl;
        applyWatermark(original, watermark);

        std::cout << "Saving result: " << argv[3] << std::endl;
        original.save(argv[3]);

        std::cout << "Watermark applied successfully.\n";

        return 0;
    }
    catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 2;
    }
}
