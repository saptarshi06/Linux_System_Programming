#include <stdio.h>
int main(){
	int a=30, b=20, c=10;
	int res=0;

	res = (a>b)?((a>c)?(a):(c)):((b>c)?(b):(c));
	printf("Largest value : %d\n",res);
	
	return 0;
}
