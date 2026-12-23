#include "bmp.hpp"

#include <cstdlib>
#include <fstream>
#include <stdexcept>

using ll = long long;

namespace {

#pragma pack(push, 1)
struct BmpHeader {
    // file 14
    char bfType[2] = {'B', 'M'};
    std::uint32_t bfSize = 0;
    std::uint16_t bfReserved1 = 0;
    std::uint16_t bfReserved2 = 0;
    std::uint32_t bfOffBits = 54;

    // info 40
    std::uint32_t biSize = 40;
    std::int32_t biWidth = 0;
    std::int32_t biHeight = 0;
    std::uint16_t biPlanes = 1;
    std::uint16_t biBitCount = 0;
    std::uint32_t biCompression = 0;
    std::uint32_t biSizeImage = 0;
    std::int32_t biXPelsPerMeter = 0;
    std::int32_t biYPelsPerMeter = 0;
    std::uint32_t biClrUsed = 0;
    std::uint32_t biClrImportant = 0;
};
#pragma pack(pop)

static_assert(sizeof(BmpHeader) == 54);
static_assert(sizeof(Pixel) == 3);

int getPadding(int width) {
    // строку из 3 * width байт дополняем до ближайшего кратного 4
    ll bytes = 3LL * width;
    return (4 - bytes % 4) % 4;
}

std::uint32_t getImageSize(int width, int height) {
    // Размер файла должен поместиться в 32 бита с заголовками
    ll rowSize = 3LL * width + getPadding(width);
    ll maxSize = UINT32_MAX - sizeof(BmpHeader);
    if (width <= 0 || height <= 0 || rowSize > maxSize / height) {
        throw std::runtime_error("Invalid size of BMP!");
    }
    return static_cast<std::uint32_t>(rowSize * height);
}

BmpHeader readHeader(std::ifstream& input) {
    BmpHeader header;
    if (!input.read(reinterpret_cast<char*>(&header), sizeof(header))) {
        throw std::runtime_error("Cannot read BMP header.");
    }
    if (header.bfType[0] != 'B' || header.bfType[1] != 'M' ||
        header.biSize != 40 || header.biPlanes != 1 ||
        header.biBitCount != 24 || header.biCompression != 0) {
        throw std::runtime_error("Needs 24-bits BMP v3!");
    }
    if (header.bfOffBits < sizeof(header) || header.biHeight == INT32_MIN) {
        throw std::runtime_error("Invalid BMP header!");
    }

    return header;
}

}

ImageBMP::ImageBMP(int w, int h, Pixel color) {
    getImageSize(w, h); // Проверяем размеры до выделения памяти
    width = w;
    height = h;
    pixels.assign(static_cast<std::size_t>(width) * height, color);
}

int ImageBMP::getWidth() const {
    return width;
}

int ImageBMP::getHeight() const {
    return height;
}

int ImageBMP::getBitCount() const {
    return bitCount;
}

std::size_t ImageBMP::index(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw std::out_of_range("Pixel is out of range!");
    }

    return static_cast<std::size_t>(y) * width + x;
}

Pixel ImageBMP::getPixel(int x, int y) const {
    return pixels[index(x, y)];
}

void ImageBMP::setPixel(int x, int y, Pixel color) {
    pixels[index(x, y)] = color;
}

void ImageBMP::load(const std::string& filename) {
    std::ifstream input(filename, std::ios::binary);
    if (!input.is_open()) {
        throw std::runtime_error("Cannot open file " + filename);
    }

    BmpHeader header = readHeader(input);
    int w = header.biWidth;
    int h = std::abs(header.biHeight);
    std::streamoff size = getImageSize(w, h);

    //Проверяем длину файла до создания вектора
    input.seekg(0, std::ios::end);
    if (input.tellg() < header.bfOffBits + size) {
        throw std::runtime_error("The BMP is missing data for some of the rows.");
    }

    // Пиксели могут начинаться позже 54го байта.
    input.seekg(header.bfOffBits);
    std::vector<Pixel> newPixels(static_cast<std::size_t>(w) * h);
    int padding = getPadding(w);
    for (int row = 0; row < h; ++row) {
        //Если высота положительная - в файле идёт нижняя строка
        int y = header.biHeight > 0 ? h - 1 - row : row;
        Pixel* line = newPixels.data() + static_cast<std::size_t>(y) * w;
        input.read(reinterpret_cast<char*>(line), 3LL * w);
        input.ignore(padding);
        if (!input.good()) {
            throw std::runtime_error("Cannot read BMP string.");
        }
    }

    width = w;
    height = h;
    pixels.swap(newPixels);
}

void ImageBMP::save(const std::string& filename) const {

    BmpHeader header;
    header.biWidth = width;
    header.biHeight = height;
    header.biBitCount = bitCount;
    header.biSizeImage = getImageSize(width, height);
    header.bfSize = header.bfOffBits + header.biSizeImage;

    std::ofstream output(filename, std::ios::binary);
    if (!output.is_open()) {
        throw std::runtime_error("Cannot create file " + filename);
    }
    output.write(reinterpret_cast<const char*>(&header), sizeof(header));

    // Пишем строки снизу вверх и дополняем нулями
    int padding = getPadding(width);
    const char zeros[3] = {};
    for (int y = height - 1; y >= 0; --y) {
        const Pixel* line = pixels.data() + static_cast<std::size_t>(y) * width;
        output.write(reinterpret_cast<const char*>(line), 3LL * width);
        output.write(zeros, padding);
    }

    output.close();
    if (!output) {
        throw std::runtime_error("Cannot write file " + filename);
    }
}


