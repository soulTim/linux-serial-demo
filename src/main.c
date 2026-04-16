#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "serial.h"

int main(void) {
	const char* serial_port = "/dev/pts/1";
	const uint32_t baudrate = 115200;
	const uint8_t send_data[] = "测试文本1: Hello World!";
	uint8_t recv_buf[256] = { 0 };
	int fd = -1;
	int sent_bytes = -1;
	int recv_bytes = -1;

	fd = serial_open(serial_port, baudrate);
	if (fd == -1)
	{
		printf("Error: Open serial port failed.\n");
		exit(EXIT_FAILURE);
	}
	printf("Info: serial port opened successfully fd = %d.\n", fd);

	sent_bytes = serial_send(fd, send_data, sizeof(send_data) - 1);
	if (sent_bytes > 0)
	{
		printf("Info: Sent %d bytes -> %s\n", sent_bytes, send_data);
	}
	else
	{
		printf("Error: send data failed.\n");
		serial_close(fd);
		exit(EXIT_FAILURE);
	}

	recv_bytes = serial_recv(fd, recv_buf, sizeof(recv_buf), 5000);
	if (recv_bytes > 0)
	{
		printf("Info: received %d bytes ->", recv_bytes);
		for (int i = 0; i < recv_bytes; i++)
		{
			printf("%c", recv_buf[i]);
		}
		printf("\n");
	}
	else if (recv_bytes == 0)
	{
		printf("Info: receive timeout (5000ms).\n ");
	}
	else {
		printf("Error: receive data failed.\n");
	}

	serial_close(fd);
	printf("Info: serial port closed.\n");

	return EXIT_SUCCESS;


}