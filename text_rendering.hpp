
#include "text.hpp"

void draw_char_at(char c, int x_at, int y_at, Frame* f, Fragment col = FRAGMENT_WHITE){
    // we first want to retrieve where we are at frame, then we want to write into its data by using bitmask
    // bitmask need to be parsed, how to do this... what is get bitmap output... it is char* but what is that is it like a ptr onto array inside... 
    const unsigned char* bm = get_bitmap(c);
    if (!bm) return;
    
    for (int y = y_at; (y < y_at + 8); ++y) {
        for (int x = x_at; (x < x_at + 8); ++x) {
            bool is_white = (bm[y - y_at] >> (7 - (x - x_at))) & 1;
            if (!is_white) {continue;}
            f->pixels[y * f->width + x] = col;
        }
    }
}

 Frame get_string_frame(std::string s, Fragment col = FRAGMENT_WHITE){
    Frame t(8, 8 * s.length());

    for (int index = 0 ; (index < s.length()); ++index)
    {
        draw_char_at(s[index], index * 8, 0, &t, col);
    }

    return t;
}

void draw_string(std::string s, Frame* intermid, Frame* f, float scale = 1.0f, int at_x = 0, int at_y = 0, Fragment col = FRAGMENT_WHITE){
    Frame text = get_string_frame(s, col);
    nearest_frame_interp(text, intermid, 0.00416666667f*s.length()*scale, 0.00740740741f*scale);
    overlay_frame(*intermid, f, at_x, at_y);
}

