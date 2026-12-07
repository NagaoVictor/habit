#include <stdio.h>
#include <termios.h>
#include <stdlib.h>
#include <unistd.h>

void get_c(char c){
	if (c=='w'){
		printf("W was pressed.\n");
	} else if (c == 'a'){
		printf("A was pressed.\n");
	} else if (c == 'd'){
		printf("D was pressed.\n");
	} else if (c == 's'){
		printf("S was pressed.\n");
	}
}

struct termios oldt, newt;

void enable(int arg1, int arg2){
	tcgetattr(STDIN_FILENO, &oldt);
	newt = oldt;

	newt.c_lflag &= ~(ICANON | ECHO);
	newt.c_cc[VMIN] = arg1;
	newt.c_cc[VTIME] = arg2;

	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

void disable(){
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}


int main(int argc, char * argv[]){
	char c;
	
	enable(1, 0);
	while(1){
		read(STDIN_FILENO, &c, 1);

		get_c(c);

		if (c == 'q') break;

	}
	disable();
	return 0;

}


