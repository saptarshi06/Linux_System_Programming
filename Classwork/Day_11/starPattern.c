#include <stdio.h>
int main(){
	int no, val=1;
	scanf("%d",&no);
	for(int j=1; j<=no; j++){
		for(int i=1; i<=no; i++){
			if(i == no){
				printf("%d\n",val);
			}
			else{
				printf("%d*",val);
			}
			val++;
		}
	}
	return 0;
}
