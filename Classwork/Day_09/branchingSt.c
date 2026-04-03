#include <stdio.h>

int main(){
	int option;
	printf("Enter total weight of cloths: ");
	scanf("%d", &option);
	printf("\n");
	printf("Choose between these options\n");

	printf("1. 1-2kg\n");
	printf("2. 2-3kg\n");
	printf("3. 3-4kg\n");
	printf("4. 5-5kg\n");
	printf("Entern the option: ");
	printf("\n");

	if(option == 1){
		printf("It will take 15 minutes");
	}
	else if(option == 2){
		printf("It will take 30 minutes");
	}
	else if(option == 3){
		printf("It will take 45 minutes");
	}
	else if(option == 4){
		printf("It will take 60 minutes");
	}
	else{
		printf("Overweight or empty");
	}
	printf("\n");
	printf("Washing complete");
	
	return 0;
}
