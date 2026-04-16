
#include <sys/select.h>
#include <sys/time.h>
#include <stddef.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include "serial.h"

int serial_open(const char *port, uint32_t baudrate) {
	int fd = open(port, O_RDWR | O_NOCTTY | O_NONBLOCK);
	if (fd == -1) {
		perror("serial_open: open port failed");
		return -1;
	}
	return fd;
}
void serial_close(int fd) {
		close(fd);
	}

int serial_send(int fd, const uint8_t* data, size_t len) {
	if (fd <0 || data == NULL || len == 0)
	{
		return -1; //参数合法性检查，嵌入式代码必须有
	}
	//write系统调用：向串口写入数据
	ssize_t bytes_written = write(fd, data, len);
	if (bytes_written == -1)
	{
		perror("serial_send:write failed");
		return -1;
	}
	return (int)bytes_written;
}

//实现 serial_recv 函数
int serial_recv(int fd, uint8_t *buf, size_t buf_len, uint32_t timeout_ms) {
	if (fd < 0 || buf == NULL || buf_len == 0)
	{
		return -1;
	}
	//超时处理：用select实现毫秒级超时
	if (timeout_ms > 0)
	{
		fd_set read_fds;
		FD_ZERO(&read_fds);
		FD_SET(fd, &read_fds);

		struct timeval tv;
		tv.tv_sec = timeout_ms / 1000;  //秒
		tv.tv_usec = (timeout_ms % 1000) * 1000; //毫秒

		//等待串口有数据可读
		int ret = select(fd + 1, &read_fds, NULL, NULL, &tv);
		if (ret == -1)
		{
			perror("serial_recv:select failed");
			return -1;
		}
		else if (ret == 0)
		{
			return 0; //超时
		}
	}
	//read系统调用：从串口读取数据
	ssize_t bytes_read = read(fd, buf, buf_len);
	if (bytes_read == -1)
	{
		if (errno != EAGAIN)
		{
			//EAGAIN是“暂时无数据”，非错误
			perror("serial_recv:read failed");
			return -1;
		}
		return 0;
	}
	return (int)bytes_read;
}