#include "jpeg_saver.h"

// stb_image_write is a single header: its implementation is compiled
// in this file, the only one that uses it.
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <algorithm>
#include <stdexcept>
#include <vector>

// From 1 (smallest file) to 100 (best image)
static const int quality = 90;

static unsigned char toByte(double channel) {
    return static_cast<unsigned char>(std::clamp(channel, 0.0, 1.0) * 255.0);
}

void JpegSaver::save(Image& image, const std::string& path) {
    const unsigned int w = image.width();
    const unsigned int h = image.height();

    // JPEG has no transparency: three bytes per pixel, not four as in PNG
    std::vector<unsigned char> pixels;
    pixels.reserve(w * h * 3);

    for (unsigned int y = 0; y < h; ++y) {
        for (unsigned int x = 0; x < w; ++x) {
            Colour c = image.pixel(x, y);
            pixels.push_back(toByte(c.r()));
            pixels.push_back(toByte(c.g()));
            pixels.push_back(toByte(c.b()));
        }
    }

    // stb returns 0 when it could not write the file
    int written = stbi_write_jpg(path.c_str(), static_cast<int>(w), static_cast<int>(h), 3, pixels.data(), quality);
    if (!written)
        throw std::runtime_error("Could not write JPEG file: " + path);
}
