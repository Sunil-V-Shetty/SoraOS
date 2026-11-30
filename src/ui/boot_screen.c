#include <soraos/boot_screen.h>
#include <soraos/framebuffer.h>
#include <soraos/logo_asset.h>

void boot_screen_draw(struct limine_framebuffer_response *response) {
    struct framebuffer fb;
    if (!framebuffer_init(&fb, response)) return;

    const uint32_t background = 0x0d121e;
    framebuffer_clear(&fb, background);
    const uint64_t scale = 2;
    uint64_t logo_width = SORAOS_LOGO_WIDTH * scale;
    uint64_t logo_height = SORAOS_LOGO_HEIGHT * scale;
    uint64_t x = fb.width > logo_width ? (fb.width - logo_width) / 2 : 0;
    uint64_t y = fb.height > logo_height ? (fb.height - logo_height) / 2 : 0;
    framebuffer_blit_rgba(&fb, soraos_logo_start, SORAOS_LOGO_WIDTH,
                          SORAOS_LOGO_HEIGHT, scale, x, y, background);
}
