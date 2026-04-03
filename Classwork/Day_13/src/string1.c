#include <stdio.h>
#include <string.h>

int main(){

	char s1[20] = "ABCD";
	char s2[20] = "ABCDE";
	char s3[40] = "";

	int len = 0;
	int ret = 0;

	len = strlen(s1);

	printf("Length of %s = %d\nSize of s1 = %ld", s1, len, sizeof(s1));

	//comparing two strings
	ret = strcmp(s1, s2);
	if(ret == 0){
		printf("\ns1 and s2 are equal");
	}
	else if(ret < 0){
		printf("\ns1 is less than s2");
	}
	else{
		printf("\ns1 is greater than s2");
	}

	//comparing strings with a passed string, and storing return value
	printf("\nret = %d", ret);
	ret = strncmp(s1, "CBD", 1);
	printf("\nret = %d", ret);


	memset(s3,'P',sizeof(s3));

    strcpy(s3, s1);

    printf("\ns3=%s",s3);
    printf("\n\n");
    for(int i=0;i<40;i++)
        putchar(s3[i]);

    memset(s3,'\0',sizeof(s3));
    
	// copies exactly first 3 characters from s1 to s3
    strncpy(s3,s1,3);
    printf("\ns3=%s",s3);

	//copies the passed string to that string
	strcpy(s1,"Hello");
	strcpy(s2,"World");

	printf("\ns1= %s\ns2= %s", s1, s2);

	//concatination
	strcat(s1," ");
	// copying concatinated string to s3
	strcpy(s3, strcat(s1, s2));
	printf("\ns3= %s", s3);


	char *token=NULL;
    char name[50];
    char age[4];
    char g[2];
    char phone[20];
    char sal[20];
    char place[30];

    strcpy(s3,"bhima|47|M|88888|45000|Banglore");
	token = strtok(s3,"|");


    strcpy(name, token);
    token = strtok(NULL, "|");
    strcpy(age, token);
    token = strtok(NULL, "|");
    strcpy(g, token);
    token = strtok(NULL, "|");
    strcpy(phone, token);
    token = strtok(NULL, "|");
    strcpy(sal, token);

    token = strtok(NULL, "|");
    strcpy(place, token);
    
    printf("\nEmployee details are\n");
    printf("\nEmpName: %s",name);
    printf("\nAge: %s",age);
    printf("\nGender: %s",g);
    printf("\nPhone: %s",phone);
    printf("\nSalaray: %s",sal);
    printf("\nLocation: %s",place);
	

	printf("\n");
	return 0;
}
