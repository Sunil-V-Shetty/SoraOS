#include <stdbool.h>
#include <stdint.h>
#include <limine.h>
#include <soraos/framebuffer.h>

static bool valid_channel(uint8_t size, uint8_t shift) {
    return size > 0 && size <= 8 && (uint16_t)size + shift <= 32;
}

bool framebuffer_init(struct framebuffer *fb, struct limine_framebuffer_response *response) {
    if (fb == 0 || response == 0 || response->framebuffer_count == 0 ||
        response->framebuffers == 0 || response->framebuffers[0] == 0) {
        return false;
    }

    struct limine_framebuffer *limine_fb = response->framebuffers[0];
    if (limine_fb->address == 0 || limine_fb->memory_model != LIMINE_FRAMEBUFFER_RGB ||
        limine_fb->bpp != 32 || limine_fb->pitch < limine_fb->width * sizeof(uint32_t) ||
        !valid_channel(limine_fb->red_mask_size, limine_fb->red_mask_shift) ||
        !valid_channel(limine_fb->green_mask_size, limine_fb->green_mask_shift) ||
        !valid_channel(limine_fb->blue_mask_size, limine_fb->blue_mask_shift)) {
        return false;
    }

    fb->limine = limine_fb;
    fb->width = limine_fb->width;
    fb->height = limine_fb->height;
    return true;
}

static uint32_t channel(uint8_t value, uint8_t size, uint8_t shift) {
    uint32_t maximum = (1u << size) - 1u;
    return ((uint32_t)value * maximum / 255u) << shift;
}

static uint32_t pack_color(const struct framebuffer *fb, uint32_t rgb) {
    struct limine_framebuffer *info = fb->limine;
    uint8_t red = (uint8_t)(rgb >> 16);
    uint8_t green = (uint8_t)(rgb >> 8);
    uint8_t blue = (uint8_t)rgb;
    return channel(red, info->red_mask_size, info->red_mask_shift) |
           channel(green, info->green_mask_size, info->green_mask_shift) |
           channel(blue, info->blue_mask_size, info->blue_mask_shift);
}

void framebuffer_pixel(struct framebuffer *fb, uint64_t x, uint64_t y, uint32_t rgb) {
    if (fb == 0 || fb->limine == 0 || x >= fb->width || y >= fb->height) return;

    volatile uint32_t *pixels = fb->limine->address;
    uint64_t stride = fb->limine->pitch / sizeof(uint32_t);
    pixels[y * stride + x] = pack_color(fb, rgb);
}

void framebuffer_fill_rect(struct framebuffer *fb, uint64_t x, uint64_t y,
                           uint64_t width, uint64_t height, uint32_t rgb) {
    if (fb == 0 || x >= fb->width || y >= fb->height) return;

    uint64_t right = width > fb->width - x ? fb->width : x + width;
    uint64_t bottom = height > fb->height - y ? fb->height : y + height;
    for (uint64_t row = y; row < bottom; row++) {
        for (uint64_t column = x; column < right; column++) {
            framebuffer_pixel(fb, column, row, rgb);
        }
    }
}

void framebuffer_clear(struct framebuffer *fb, uint32_t rgb) {
    if (fb != 0) framebuffer_fill_rect(fb, 0, 0, fb->width, fb->height, rgb);
}

void framebuffer_blit_rgba(struct framebuffer *fb, const uint8_t *pixels,
                           uint64_t width, uint64_t height, uint64_t scale,
                           uint64_t x, uint64_t y, uint32_t background_rgb) {
    if (fb == 0 || pixels == 0 || scale == 0) return;

    uint8_t bg_red = (uint8_t)(background_rgb >> 16);
    uint8_t bg_green = (uint8_t)(background_rgb >> 8);
    uint8_t bg_blue = (uint8_t)background_rgb;
    for (uint64_t source_y = 0; source_y < height; source_y++) {
        for (uint64_t source_x = 0; source_x < width; source_x++) {
            const uint8_t *source = &pixels[(source_y * width + source_x) * 4];
            uint32_t inverse_alpha = 255u - source[3];
            uint8_t red = (uint8_t)(source[0] + bg_red * inverse_alpha / 255u);
            uint8_t green = (uint8_t)(source[1] + bg_green * inverse_alpha / 255u);
            uint8_t blue = (uint8_t)(source[2] + bg_blue * inverse_alpha / 255u);
            uint32_t rgb = ((uint32_t)red << 16) | ((uint32_t)green << 8) | blue;
            framebuffer_fill_rect(fb, x + source_x * scale, y + source_y * scale,
                                  scale, scale, rgb);
        }
    }
}

