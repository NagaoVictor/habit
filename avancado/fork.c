#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(){
	pid_t child_pid;
	printf("O id do processo do programa principal e %d\n", (int)getpid());

	child_pid = fork();
	if (child_pid != 0){
		printf("Esse e o processo pai, com id %d\n", (int)getpid());
		printf("O id do processo filho e %d\n", (int)child_pid);
	} else {
		printf("Esse e o processo filho, com id %d\n", (int)getpid());
	}
	return 0;

}
