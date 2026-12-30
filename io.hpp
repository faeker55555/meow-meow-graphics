#define STB_IMAGE_IMPLEMENTATION
#pragma once
#include "stb_image.h"
#include <iostream>
#include "primitives.hpp"

Frame from_png(std::string path) {
    int width, height, channels;

    unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
    Frame image(height,width);
    if (data) {
        std::cout << "Loaded: " << width << "x" << height << "\n";
        // Access pixels: data[(y * width + x) * 4 + channel]
        
        for (int x = 0; (x < width); ++x) {
            for (int y = 0; (y < height); ++y) {

                image.pixels[y * width + x].color.x = data[(y * width + x) * 4 + 0];
                image.pixels[y * width + x].color.y = data[(y * width + x) * 4 + 1];
                image.pixels[y * width + x].color.z = data[(y * width + x) * 4 + 2];
                image.pixels[y * width + x].color.w = data[(y * width + x) * 4 + 3];
            }
        }


    }
    stbi_image_free(data);
    return image;
}

