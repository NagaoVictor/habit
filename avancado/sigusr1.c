#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>


sig_atomic_t sigusr1_count = 0;
//int sigusr1_count = 0;


void handler(int signal_number){
	++sigusr1_count;
}

int main(){
	struct sigaction sa;
	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = &handler;
	sigaction(SIGUSR1, &sa, NULL);

	for (int i =0; 10> i; i++){
		printf("{%d}Hello friend\n", i);
	}

	printf("SIGUSR1 foi incrementada %d vezes\n", sigusr1_count);
	return 0;

}
