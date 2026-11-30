#include <soraos/console.h>
#include <soraos/framebuffer.h>

static struct framebuffer screen;
static const uint32_t background = 0x0d121e;
static const uint32_t foreground = 0xf5f7fa;
static uint64_t cursor_x;
static uint64_t cursor_y;
static uint64_t first_row;
static const uint64_t scale = 2;
static const uint64_t cell_width = 12;
static const uint64_t cell_height = 18;

static const uint8_t letters[26][7] = {
    {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30}, {14,17,16,16,16,17,14},
    {30,17,17,17,17,17,30}, {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15}, {17,17,17,31,17,17,17}, {14,4,4,4,4,4,14},
    {7,2,2,2,18,18,12}, {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17}, {17,25,21,19,17,17,17}, {14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16}, {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30}, {31,4,4,4,4,4,4}, {17,17,17,17,17,17,14},
    {17,17,17,17,17,10,4}, {17,17,17,21,21,21,10}, {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4}, {31,1,2,4,8,16,31}
};

static const uint8_t digits[10][7] = {
    {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14}, {14,17,1,2,4,8,31},
    {30,1,1,14,1,1,30}, {2,6,10,18,31,2,2}, {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8}, {14,17,17,14,17,17,14},
    {14,17,17,15,1,1,14}
};

static void draw_glyph(char character) {
    const uint8_t *glyph = 0;
    if (character >= 'a' && character <= 'z') character -= 'a' - 'A';
    if (character >= 'A' && character <= 'Z') glyph = letters[character - 'A'];
    if (character >= '0' && character <= '9') glyph = digits[character - '0'];

    if (glyph != 0) {
        for (uint64_t row = 0; row < 7; row++) {
            for (uint64_t column = 0; column < 5; column++) {
                if (glyph[row] & (1u << (4 - column))) {
                    framebuffer_fill_rect(&screen, cursor_x + column * scale,
                        cursor_y + row * scale, scale, scale, foreground);
                }
            }
        }
    } else if (character == '>') {
        framebuffer_fill_rect(&screen, cursor_x, cursor_y + 4 * scale, 3 * scale, scale, foreground);
        framebuffer_fill_rect(&screen, cursor_x + 2 * scale, cursor_y + 3 * scale, scale, scale, foreground);
        framebuffer_fill_rect(&screen, cursor_x + 3 * scale, cursor_y + 2 * scale, scale, scale, foreground);
        framebuffer_fill_rect(&screen, cursor_x + 2 * scale, cursor_y + scale, scale, scale, foreground);
    } else if (character == '.') {
        framebuffer_fill_rect(&screen, cursor_x + 2 * scale, cursor_y + 6 * scale,
                              scale, scale, foreground);
    }
    cursor_x += cell_width;
}

void console_init(struct limine_framebuffer_response *response) {
    if (!framebuffer_init(&screen, response)) return;
    first_row = (screen.height * 3) / 4;
    cursor_x = 16;
    cursor_y = first_row;
}

void console_clear(void) {
    if (screen.limine == 0) return;
    framebuffer_fill_rect(&screen, 0, first_row, screen.width,
                          screen.height - first_row, background);
    cursor_x = 16;
    cursor_y = first_row;
}

void console_put_char(char character) {
    if (screen.limine == 0) return;
    if (character == '\r') return;
    if (character == '\n') {
        cursor_x = 16;
        cursor_y += cell_height;
    } else if (character == '\b') {
        if (cursor_x >= 16 + cell_width) cursor_x -= cell_width;
        framebuffer_fill_rect(&screen, cursor_x, cursor_y, cell_width, cell_height, background);
    } else {
        draw_glyph(character);
    }

    if (cursor_y + cell_height > screen.height) console_clear();
}

void console_write(const char *text) {
    while (*text != '\0') console_put_char(*text++);
}
