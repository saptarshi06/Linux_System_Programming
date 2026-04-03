#include <iostream>
#include <unistd.h>

using namespace std;
int main(int argc, char *argv[]){
    // system("clear");
    // system("date");
    for(int i=0; i<argc; i++){
        cout<<"argv["<<i<<"]"<<argv[i]<<endl;
    }

    return 0;
}