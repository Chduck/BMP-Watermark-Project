#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct Pixel {
    std::uint8_t blue = 0;
    std::uint8_t green = 0;
    std::uint8_t red = 0;
};

class ImageBMP {
public:
    ImageBMP() = default;
    ImageBMP(int w, int h, Pixel color);

    void load(const std::string& filename);
    void save(const std::string& filename) const;

    int getWidth() const;
    int getHeight() const;
    int getBitCount() const;

    // Точка (0, 0) находится в левом верхнем углу.
    Pixel getPixel(int x, int y) const;
    void setPixel(int x, int y, Pixel color);

private:
    int width = 0;
    int height = 0;
    std::uint16_t bitCount = 24;
    std::vector<Pixel> pixels;

    std::size_t index(int x, int y) const;
};
