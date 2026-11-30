#ifndef SORAOS_FRAMEBUFFER_H
#define SORAOS_FRAMEBUFFER_H

#include <stdbool.h>
#include <stdint.h>
#include <limine.h>

struct framebuffer {
    struct limine_framebuffer *limine;
    uint64_t width;
    uint64_t height;
};

bool framebuffer_init(struct framebuffer *fb, struct limine_framebuffer_response *response);
void framebuffer_clear(struct framebuffer *fb, uint32_t rgb);
void framebuffer_pixel(struct framebuffer *fb, uint64_t x, uint64_t y, uint32_t rgb);
void framebuffer_fill_rect(struct framebuffer *fb, uint64_t x, uint64_t y,
                           uint64_t width, uint64_t height, uint32_t rgb);
void framebuffer_blit_rgba(struct framebuffer *fb, const uint8_t *pixels,
                           uint64_t width, uint64_t height, uint64_t scale,
                           uint64_t x, uint64_t y, uint32_t background_rgb);
#endif
