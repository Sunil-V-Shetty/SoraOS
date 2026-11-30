#ifndef SORAOS_SERIAL_H
#define SORAOS_SERIAL_H

void serial_init(void);
void serial_write_char(char character);
void serial_write(const char *message);

#endif
