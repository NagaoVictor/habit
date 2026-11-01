#include <stdio.h>

int main(void){
	int i;
	float f[4];

	f[0] = 3.14159;
	f[1] = 1.41421;
	f[2] = 1.61804;
	f[3] = 2.71828;
	f[4] = 1.61100;
	
	printf("---\n");
	printf("%d\n", sizeof(f));
	printf("---\n");

	for (i =0; i<5; i++){
		printf("%f\n", f[i]);
		printf("%zu\n", f[i]);
	}


}
