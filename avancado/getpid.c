#include <stdio.h>
#include <unistd.h>

int main(){
	printf("O id do processo e %d\n", (int)getpid());
	printf("O id do processo pai e %d\n", (int)getppid());
	return 0;
}
