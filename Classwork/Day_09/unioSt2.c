#include <stdio.h>
#include <string.h>
int main(){
	char str[30];
	printf("Enter your name: ");
	//scanf("%s\n",char);
	//printf("\n");
	/*
	fgets(str, 29, stdin);
	//printf("Hi %s",str);

	for(int i=0; i<30; i++){
		printf("%c = %d\n",str[i],str[i]);
	}

	str[strlen(str)-1]='\0';
	for(int i=0; i<30; i++){
		printf("%c = %d\n",str[i],str[i]);
	}
	*/
	scanf("%[^\n]s",str);
	printf("Hi %s !!\n",str);
	
	return 0;
}
