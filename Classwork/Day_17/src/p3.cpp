#include <iostream>
using namespace std;

/*
how no of arguments are being counted
*/

int main(int argc, char **argv){
    cout<<"No of args passed: "<<argc<<endl;

    // for(int i=0; i<argc; i++){
    //     cout<<"argv["<<i<<"]: "<<argv[i]<<endl;
    // }

    if(argc != 3){
        cout<<"supply correct args"<<endl;
    }

    return EXIT_SUCCESS;
}
