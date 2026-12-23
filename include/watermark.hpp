#pragma once

#include "bmp.hpp"

Pixel blendPixel(Pixel original, Pixel mark);

void applyWatermark(ImageBMP& base, const ImageBMP& mark);
