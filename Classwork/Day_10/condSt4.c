#include <stdio.h>
int main()
{
	int option;
LABEL:
	printf("Choose from these options: \n");
	printf("1. 1-2 kg\n");
	printf("2. 2-3 kg\n");
	printf("3. 3-4 kg\n");
	printf("4. 4-5 kg\n");

	printf("Enter your option : ");
	scanf("%d",&option);
	printf("\n");

	switch(option){
	case 1:
		printf("Washing will take 15 minutes !\n");
		break;
	case 2:
		printf("Washing will take 30 minutes !\n");
		break;
	case 3:
		printf("Washing will take 45 minutes !\n");
		break;
	case 4:
		printf("Washing will take 60 minutes !\n");
		break;
	default:
		printf("Either overweight or empty !\n\n");
		goto LABEL;
		break;
	}
	printf("\n");
	return 0;
}
