#ifndef SORAOS_CONSOLE_H
#define SORAOS_CONSOLE_H

#include <limine.h>

void console_init(struct limine_framebuffer_response *response);
void console_write(const char *text);
void console_put_char(char character);
void console_clear(void);

#endif
