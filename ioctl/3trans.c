#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/gpio.h>
#include <string.h>

#define PORT1 26

struct gpiohandle_request req;
struct gpiohandle_data data;

int main(){
	memset(&req, 0, sizeof(req));
	memset(&data, 0, sizeof(data));
	


}
