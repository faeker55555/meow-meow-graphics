#include "MiniFB.h"
#include <vector>
#include <iostream>
#include <chrono>
#include "primitives.hpp"
#include "text_rendering.hpp"

int WIDTH = 1920/2;
int HEIGHT = 1080/2;

void on_resize(struct mfb_window *window, int width, int height){
    WIDTH = 1920/2;
    HEIGHT = 1080/2;
}

int main() {
    struct mfb_window *window = mfb_open_ex("GRAPHICS", WIDTH, HEIGHT, MFB_WF_RESIZABLE);
    if (!window) {
        std::cerr << "Failed to open window!" << std::endl;
        return -1;
    }

    std::vector<uint32_t> draw_buffer(WIDTH * HEIGHT);
    uint64_t frame_counter = 0;
    Frame current_frame(HEIGHT, WIDTH);
    Frame intermid(HEIGHT, WIDTH);

    while (true) {
        auto start = std::chrono::steady_clock::now();
        frame_counter++;

        // test loop setting frame to UV + Blue as time
        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                uint8_t r = (x * 255) / WIDTH;
                uint8_t g = (y * 255) / HEIGHT;
                uint8_t b = frame_counter;
                uint8_t a = 255;
                Fragment out = {vec4((float)(r),(float)(g),(float)(b),(float)(a)), 1};
                
                current_frame.pixels[y * WIDTH + x] = out;   
            }
        }
        
        //Frame text = get_string_frame("TEST:" + std::to_string(static_cast<int>(frame_counter)));
        //Frame text = get_string_frame("POBEDA");
        //nearest_frame_interp(text, &intermid, 0.25f, 0.25f);
        //overlay_frame(intermid, &current_frame, 0, 0);
        draw_string("SMALL WHITE TEXT", &intermid, &current_frame, 2.0f, 0, 0);
        draw_string("I AM RED AND ALSO BIGGER", &intermid, &current_frame, 4.0f, 0, 16,FRAGMENT_RED);
        auto end = std::chrono::steady_clock::now();


        from_frame(current_frame, &draw_buffer);


        int state = mfb_update_ex(window, draw_buffer.data(), WIDTH, HEIGHT);

        if (state < 0) {
            break;
        }
    }

    mfb_close(window);
    return 0;
}

