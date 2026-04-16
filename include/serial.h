#ifndef SERIAL_H
#define SERIAL_H

#include <termios.h>
#include <stdint.h>
#include <stddef.h>

int serial_open(const char* port, uint32_t baudrate);
int serial_send(int fd, const uint8_t* data, size_t len);
int serial_recv(int fd, uint8_t* buf, size_t buf_len, uint32_t timeout_ms);
void serial_close(int fd);


#endif // !SERIAL_H
