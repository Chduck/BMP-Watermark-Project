#include "watermark.hpp"

#include <stdexcept>

// считает коэф цвета для пикселя, что бы новый цвет был виден и не сливался с фоном
static std::uint8_t average(int a, int b) {
    return static_cast<std::uint8_t>((a + b) / 2);
}

// 
Pixel blendPixel(Pixel original, Pixel mark) {
    return { average(original.blue, mark.blue), average(original.green, mark.green), average(original.red, mark.red) };
}

void applyWatermark(ImageBMP& base, const ImageBMP& mark) {
    // Совмещаем правые нижние углы и находим начало знака
    int startX = base.getWidth() - mark.getWidth();
    int startY = base.getHeight() - mark.getHeight();

    if (startX < 0 || startY < 0) {
        throw std::runtime_error("Watermark does not fit inside the image!");
    }

    for (int y = 0; y < mark.getHeight(); ++y) {
        for (int x = 0; x < mark.getWidth(); ++x) {
            int baseX = startX + x;
            int baseY = startY + y;

            Pixel original = base.getPixel(baseX, baseY);
            Pixel logo = mark.getPixel(x, y);
            
            base.setPixel(baseX, baseY, blendPixel(original, logo));
        }
    }
}
