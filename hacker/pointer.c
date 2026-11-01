#include <stdio.h>

int main(void){
	int i = 10;

	printf("The value of i is %d\n", i);
	printf("And its address is %p\n", (void *)&i);
	printf("And other way to print the pointer is %p\n", &i);


}
