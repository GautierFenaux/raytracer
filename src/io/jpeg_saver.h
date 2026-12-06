#pragma once

#include <string>
#include "image_saver.h"

class JpegSaver : public ImageSaver {
public:
    void save(Image& image, const std::string& path) override;
};
