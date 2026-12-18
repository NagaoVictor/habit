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

<<<<<<< HEAD
  newt.c_lflag &= ~(ICANON | ECHO);
  newt.c_cc[VMIN] = 1; // key by key
  newt.c_cc[VTIME] = 1; // No timeout
  
  tcsetattr(STDIN_FILENO, TCSANOW, &newt); // TCSANOW allow change the settings without wait the data queue  
=======
	newt.c_lflag &= ~(ICANON | ECHO);
	newt.c_cc[VMIN] = arg1;
	newt.c_cc[VTIME] = arg2;

	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
>>>>>>> 8678d1d1abeab65f51c1f15dc5d6e415bcfc6b57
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


