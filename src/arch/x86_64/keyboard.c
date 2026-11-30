#include <stdbool.h>
#include <stdint.h>
#include <soraos/keyboard.h>

#define PS2_STATUS_PORT 0x64
#define PS2_DATA_PORT 0x60

static bool shift_down;
static bool caps_lock;

static inline uint8_t port_read(uint16_t port) {
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

static char letter_for_scancode(uint8_t code) {
    switch (code) {
        case 0x10: return 'q'; case 0x11: return 'w'; case 0x12: return 'e';
        case 0x13: return 'r'; case 0x14: return 't'; case 0x15: return 'y';
        case 0x16: return 'u'; case 0x17: return 'i'; case 0x18: return 'o';
        case 0x19: return 'p'; case 0x1e: return 'a'; case 0x1f: return 's';
        case 0x20: return 'd'; case 0x21: return 'f'; case 0x22: return 'g';
        case 0x23: return 'h'; case 0x24: return 'j'; case 0x25: return 'k';
        case 0x26: return 'l'; case 0x2c: return 'z'; case 0x2d: return 'x';
        case 0x2e: return 'c'; case 0x2f: return 'v'; case 0x30: return 'b';
        case 0x31: return 'n'; case 0x32: return 'm'; default: return 0;
    }
}

void keyboard_init(void) {
    shift_down = false;
    caps_lock = false;
}

int keyboard_poll_char(void) {
    if ((port_read(PS2_STATUS_PORT) & 1u) == 0) return -1;

    uint8_t code = port_read(PS2_DATA_PORT);
    if (code == 0xe0) return -1; /* Ignore extended keys for this first driver. */

    bool released = (code & 0x80u) != 0;
    code &= 0x7fu;
    if (code == 0x2a || code == 0x36) {
        shift_down = !released;
        return -1;
    }
    if (released) return -1;
    if (code == 0x3a) {
        caps_lock = !caps_lock;
        return -1;
    }
    if (code == 0x1c) return '\n';
    if (code == 0x0e) return '\b';
    if (code == 0x39) return ' ';

    char letter = letter_for_scancode(code);
    if (letter != 0) {
        bool uppercase = shift_down != caps_lock;
        return uppercase ? letter - ('a' - 'A') : letter;
    }

    static const char digits[] = "1234567890";
    static const char shifted_digits[] = "!@#$%^&*()";
    if (code >= 0x02 && code <= 0x0b) {
        uint8_t index = code - 0x02;
        return shift_down ? shifted_digits[index] : digits[index];
    }
    if (code == 0x33) return shift_down ? '<' : ',';
    if (code == 0x34) return shift_down ? '>' : '.';
    if (code == 0x35) return shift_down ? '?' : '/';
    if (code == 0x0c) return shift_down ? '_' : '-';
    if (code == 0x0d) return shift_down ? '+' : '=';
    return -1;
}
