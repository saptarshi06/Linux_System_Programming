// Changing temperature from celcius to fahrenheit
#include <stdio.h>

int main(){

	float temp_f;
	float temp_c;
	printf("Enter temperature in celcius : ");
	scanf("%f", &temp_c);
	printf("\n");
	temp_f = (temp_c*1.8)+32;

	printf("Temperature in fahrenheit is : %.2f\n", temp_f);
	return 0;
}
