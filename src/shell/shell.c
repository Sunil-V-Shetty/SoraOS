#include <stdbool.h>
#include <soraos/console.h>
#include <soraos/keyboard.h>
#include <soraos/serial.h>
#include <soraos/shell.h>

static char uppercase(char character) {
    if (character >= 'a' && character <= 'z') return character - ('a' - 'A');
    return character;
}

static bool equals(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (uppercase(*left++) != uppercase(*right++)) return false;
    }
    return *left == '\0' && *right == '\0';
}

static void print_prompt(void) {
    console_write("> ");
}

static void run_command(const char *command) {
    if (equals(command, "HELP")) {
        console_write("HELP CLEAR ABOUT\n");
    } else if (equals(command, "CLEAR")) {
        console_clear();
    } else if (equals(command, "ABOUT")) {
        console_write("SORAOS X86 64\n");
    } else if (command[0] != '\0') {
        console_write("UNKNOWN COMMAND\n");
    }
}

void shell_run(struct limine_framebuffer_response *framebuffer) {
    char command[64];
    unsigned int length = 0;

    console_init(framebuffer);
    keyboard_init();
    print_prompt();

    for (;;) {
        int key = keyboard_poll_char();
        if (key < 0) {
            __asm__ volatile ("pause");
            continue;
        }

        char character = (char)key;
        if (character == '\n') {
            console_put_char('\n');
            serial_write("\r\n");
            command[length] = '\0';
            run_command(command);
            length = 0;
            print_prompt();
        } else if (character == '\b') {
            if (length > 0) {
                command[--length] = '\0';
                console_put_char('\b');
                serial_write_char('\b');
            }
        } else if (character >= 32 && character <= 126 && length < sizeof(command) - 1) {
            command[length++] = character;
            console_put_char(character);
            serial_write_char(character);
        }
    }
}
