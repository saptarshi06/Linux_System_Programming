#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void display(char [][20], int);
void sort(char [][20], int);

int main(){

    char cPlayer[5][20]={
        "Dhoni",
        "Rohit",
        "Kachra",
        "Virat",
        "Gautam"
    };

    printf("Players name entered: \n");
    display(cPlayer, 5);
    printf("\n");

    printf("Players after sorting: \n");
    sort(cPlayer, 5);
    display(cPlayer, 5);
    
    //printf("\n");
    return 0;
}

void display(char players[][20], int n){
    for(int i=0; i<n; i++){
        printf("%s\n", players[i]);
    }
}

void sort(char player[][20], int n){
    char temp[20];
    for(int i=0; i<n-1; i++){
        for(int j=i+1; j<n; j++){
            if(strcmp(player[i], player[j]) > 0){
                strcpy(temp, player[i]);
                strcpy(player[i], player[j]);
                strcpy(player[j], temp);
            }
        }
    }
}