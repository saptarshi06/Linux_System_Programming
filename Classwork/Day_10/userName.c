//User name validation using while loop 
#include <stdio.h>
#include <string.h>

int main(){
	char str[8];

	LABEL:
		printf("Enter username : ");
		scanf("%s", str);
		while(strlen(str) < 8){
			printf("User name length below 8, re enter username\n");
			goto LABEL;
		}
	printf("Name entered \n");
	return 0;
}
