#pragma once
#include <cmath>

struct vec2 {
    float x, y;
    
    vec2() : x(0.0f), y(0.0f) {}
    vec2(float x, float y):
    x(x), y(y) {}

    // vector ops
    vec2 operator+(const vec2& other) {
        return {x + other.x, y + other.y};
    }
    vec2 operator-(const vec2& other){
        return {x - other.x, y - other.y};
    }
    vec2 operator*(const vec2& other){
        return {x * other.x, y * other.y};
    }
    vec2 operator/(const vec2& other){
        return {x / other.x, y / other.y};
    }

    // scalar ops
    vec2 operator+(const float other) {
        return {x + other, y + other};
    }
    vec2 operator-(const float other){
        return {x - other, y - other};
    }
    vec2 operator*(const float other){
        return {x * other, y * other};
    }
    vec2 operator/(const float other){
        return {x / other, y / other};
    }

    // geometry stuff

    float distance(const vec2& other){
        float dx = (x-other.x);
        float dy = (y-other.y);
        return std::sqrt(dx*dx + dy*dy);
    }

};

struct vec3 {
    float x, y, z;
    
    vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    vec3(float x, float y, float z):
    x(x), y(y), z(z) {}

    // vector ops
    vec3 operator+(const vec3& other) {
        return {x + other.x, y + other.y, z + other.z};
    }
    vec3 operator-(const vec3& other){
        return {x - other.x, y - other.y, z - other.z};
    }
    vec3 operator*(const vec3& other){
        return {x * other.x, y * other.y, z * other.z};
    }
    vec3 operator/(const vec3& other){
        return {x / other.x, y / other.y, z / other.z};
    }

    // scalar ops
    vec3 operator+(const float other) {
        return {x + other, y + other, z + other};
    }
    vec3 operator-(const float other){
        return {x - other, y - other, z - other};
    }
    vec3 operator*(const float other){
        return {x * other, y * other, z * other};
    }
    vec3 operator/(const float other){
        return {x / other, y / other, z / other};
    }

};

struct vec4 {
    float x, y, z, w;
    vec4() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
    vec4(float x, float y, float z, float w):
        x(x), y(y), z(z), w(w) {}

    // vector ops
    vec4 operator+(const vec4& other) {
        return {x + other.x, y + other.y, z + other.z, w + other.w};
    }
    vec4 operator-(const vec4& other){
        return {x - other.x, y - other.y, z - other.z, w - other.w};
    }
    vec4 operator*(const vec4& other){
        return {x * other.x, y * other.y, z * other.z, w * other.w};
    }
    vec4 operator/(const vec4& other){
        return {x / other.x, y / other.y, z / other.z, w / other.w};
    }

    // scalar ops
    vec4 operator+(const float other) {
        return {x + other, y + other, z + other, w + other};
    }
    vec4 operator-(const float other){
        return {x - other, y - other, z - other, w - other};
    }
    vec4 operator*(const float other){
        return {x * other, y * other, z * other, w * other};
    }
    vec4 operator/(const float other){
        return {x / other, y / other, z / other, w / other};
    }

};

// some atan2d from the web
// Fast atan2 approximation returning degrees in [-180.0f, 180.0f]
// Max error: ~0.085 degrees
[[nodiscard]] constexpr float atan2d(float y, float x) noexcept {
    if (x == 0.0f && y == 0.0f) return 0.0f;

    const float abs_y = y < 0.0f ? -y : y;
    const float abs_x = x < 0.0f ? -x : x;

    const bool swap = abs_x < abs_y;
    const float z = swap ? (abs_x / abs_y) : (abs_y / abs_x);

    // Rajan's formula with coefficients pre-multiplied by (180 / pi)
    float angle = 45.0f * z - z * (z - 1.0f) * (14.020277f + 3.798710f * z);

    if (swap) angle = 90.0f - angle;
    if (x < 0.0f) angle = 180.0f - angle;
    if (y < 0.0f) angle = -angle;

    return angle;
}

inline float sind(float deg) {
    deg = fmodf(deg, 360.0f);
    if (deg > 180.0f)  deg -= 360.0f;
    if (deg < -180.0f) deg += 360.0f;
    if (deg > 90.0f)   deg = 180.0f - deg;
    if (deg < -90.0f)  deg = -180.0f - deg;

    constexpr float B = 4.0f / 180.0f;
    constexpr float C = -4.0f / (180.0f * 180.0f);
    constexpr float P = 0.225f;

    float y = B * deg + C * deg * std::abs(deg);
    return P * (y * std::abs(y) - y) + y;
}

vec2 rotate_point_around(vec2 a, vec2 b, float rot){
    vec2 d = a - b;
    float c_rot = sind(rot+90);
    float s_rot = sind(rot);
    float delta_x = c_rot * d.x - s_rot * d.y;
    float delta_y = s_rot * d.x + c_rot * d.y;
    vec2 c = vec2{b.x + delta_x, b.y + delta_y};
    return c;
}

struct Fragment {
    vec4 color;
    float depth;
};

#define FRAGMENT_WHITE Fragment{ vec4(255.0f, 255.0f, 255.0f, 255.0f), (float)(0.0f) }
#define FRAGMENT_RED Fragment{ vec4(255.0f, 0.0f, 0.0f, 255.0f), (float)(0.0f) }
#define FRAGMENT_BLACK Fragment{ vec4(0.0f, 0.0f, 0.0f, 1.0f), (float)(0.0f) }

struct Frame {
    int height = 16;
    int width = 9;
    std::vector<Fragment> pixels;
    Frame(int h,int w):
        height(h),
        width(w),
        pixels(w*h) {}
};

uint8_t convert_to_byte(float color)
{
    uint8_t output;
    output = (uint8_t)(color);
    return output;
}

void nearest_frame_interp(Frame a, Frame* b, float scale_x = 1.0f, float scale_y = 1.0f){
    for (int y = 0; (y < b->height); ++y) {
        for (int x = 0; (x < b->width); ++x) {
            if ((y >= (b->height*scale_y)) | (x >= (b->width*scale_x))) {continue;}
            float uv_y = ((float)y / b->height);
            float uv_x = ((float)x / b->width);
            // here we add 0.5f to round to highest, this makes boundaries of texture like better cheaply
            int x_on_a = ((uv_x * a.width) / scale_x) + 0.0f;
            x_on_a = (x_on_a >= a.width) ? a.width : x_on_a;
            int y_on_a = ((uv_y * a.height) / scale_y) + 0.0f;
            y_on_a = (y_on_a >= a.height) ? (a.height - 1): y_on_a;
            b->pixels[y * b->width + (x % b->width)] = //Fragment{ vec4(x_on_a*1.0f, y_on_a*1.0f, 0.0f, 1.0f), (float)(0.0f) };
a.pixels[y_on_a * a.width + (x_on_a % a.width)]; 
        }
    }
}

void overlay_frame(Frame a, Frame* b){
    for (int y = 0; (y < b->height); ++y) {
        for (int x = 0; (x < b->width); ++x) {
            vec4 a_col = a.pixels[y * a.width + x].color; 
            b->pixels[y * b->width + x].color = b->pixels[y * b->width + x].color + a_col;
        }
    }
}
void overlay_frame(Frame a, Frame* b, int x_of, int y_of){
    for (int y = 0; (y < b->height); ++y) {
        for (int x = 0; (x < b->width); ++x) {
            if ((y + y_of >= b-> height) | (x + x_of >= b->width)) {continue;}
            vec4 a_col = a.pixels[y * a.width + x].color; 
            vec4 b_col = b->pixels[(y+y_of) * b->width + (x+x_of)].color; 
            float alpha = (a_col.w) / 255;
            float _alpha = 1.0f - alpha;
            b->pixels[(y+y_of) * b->width + (x+x_of)].color = vec4(a_col.x*alpha,a_col.y*alpha,a_col.z*alpha,a_col.w) + vec4(b_col.x*_alpha,b_col.y*_alpha,b_col.z*_alpha,b_col.w);
        }
    }
}

void from_fragment(Fragment i, uint32_t* buffer) {
    *buffer = (convert_to_byte(i.color.w) << 24) | (convert_to_byte(i.color.x) << 16) | (convert_to_byte(i.color.y) << 8) | (convert_to_byte(i.color.z));
}

void clear(Frame* i){
    for (int y = 0; (y < i->height); ++y) {
        for (int x = 0; (x < i->width); ++x) {
            i->pixels[y * i->width + x].color = vec4(0.0f,0.0f,0.0f,0.0f);
        }
    }
}
void from_frame(Frame i, std::vector<uint32_t>* buffer) {
    // here we create elements in buffer if they don't exist (resize does this) and then get acces to data + write in for loop
    size_t total_pixels = static_cast<size_t>(i.height * i.width);

    buffer->resize(total_pixels);

    uint32_t* raw_buffer = buffer->data();
    #pragma omp parallel for
    for (size_t index = 0; (index < total_pixels); ++index){
        const Fragment frag = i.pixels[index];

        raw_buffer[index] = 
            (convert_to_byte(frag.color.w) << 24) |
            (convert_to_byte(frag.color.x) << 16) |
            (convert_to_byte(frag.color.y) << 8)  |
            (convert_to_byte(frag.color.z));
    }
}

