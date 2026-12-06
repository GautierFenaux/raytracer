#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <filesystem>
#include <string>
#include "io/jpeg_saver.h"
#include "render/image.h"

// stb_image reads the file back. It is only needed here, so its
// implementation is compiled in this file.
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// JPEG is lossy: a colour read back is close to the one written, not equal.
// Bytes go from 0 to 255.
static const double byteTolerance = 10.0;

static void requirePixelNear(const unsigned char* pixels, int width, int x, int y,
                             int red, int green, int blue) {
    const unsigned char* pixel = pixels + 3 * (y * width + x);
    REQUIRE_THAT(static_cast<double>(pixel[0]), Catch::Matchers::WithinAbs(red, byteTolerance));
    REQUIRE_THAT(static_cast<double>(pixel[1]), Catch::Matchers::WithinAbs(green, byteTolerance));
    REQUIRE_THAT(static_cast<double>(pixel[2]), Catch::Matchers::WithinAbs(blue, byteTolerance));
}

TEST_CASE("JpegSaver: the file it writes can be read back", "[jpeg]") {
    // Four 16x16 squares, one colour each, so that a flipped or
    // transposed image is caught:
    //   red   | green
    //   blue  | white
    Image image(32, 32);
    for (unsigned int y = 0; y < 32; ++y) {
        for (unsigned int x = 0; x < 32; ++x) {
            bool left = x < 16;
            bool top = y < 16;
            if (top && left)        image.setPixel(x, y, Colour(1.0, 0.0, 0.0));
            else if (top && !left)  image.setPixel(x, y, Colour(0.0, 1.0, 0.0));
            else if (!top && left)  image.setPixel(x, y, Colour(0.0, 0.0, 1.0));
            else                    image.setPixel(x, y, Colour(1.0, 1.0, 1.0));
        }
    }

    std::string path = (std::filesystem::temp_directory_path() / "raytracer_test_jpeg_saver.jpg").string();
    std::filesystem::remove(path);

    JpegSaver saver;
    saver.save(image, path);

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 3);

    REQUIRE(pixels != nullptr);
    REQUIRE(width == 32);
    REQUIRE(height == 32);

    // The middle of each square, away from the borders where JPEG blurs colours
    requirePixelNear(pixels, width, 8, 8, 255, 0, 0);
    requirePixelNear(pixels, width, 24, 8, 0, 255, 0);
    requirePixelNear(pixels, width, 8, 24, 0, 0, 255);
    requirePixelNear(pixels, width, 24, 24, 255, 255, 255);

    stbi_image_free(pixels);
    std::filesystem::remove(path);
}
