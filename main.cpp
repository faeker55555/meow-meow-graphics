#include "MiniFB.h"
#include <vector>
#include <iostream>
#include <chrono>
#include "primitives.hpp"
#include "text_rendering.hpp"
#include "io.hpp"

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
    Frame image = from_png("l3_w1.png");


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
        draw_string("ABCDEF", &intermid, &current_frame, 2.0f, 0, 0);
        clear(&intermid);
        draw_string("FAEK GL", &intermid, &current_frame, 4.0f, frame_counter, 16, FRAGMENT_RED);
        clear(&intermid);

        vec2 center_pos = {100,200};
        vec2 start_pos = {200,200};
        vec2 pebbles = rotate_point_around(center_pos, start_pos, frame_counter % 360);
        nearest_frame_interp(image, &intermid, 0.1f, 0.1f);
        overlay_frame(intermid,&current_frame,pebbles.x,pebbles.y);
        clear(&intermid);
        auto end = std::chrono::steady_clock::now();

        from_frame(current_frame, &draw_buffer);
        //from_frame(image, &draw_buffer);

        int state = mfb_update_ex(window, draw_buffer.data(), WIDTH, HEIGHT);

        if (state < 0) {
            break;
        }
    }

    mfb_close(window);
    return 0;
}

