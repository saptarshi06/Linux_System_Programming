#include <iostream>
//using namespace std;

namespace sam{
    void print(char ch){
        std::cout<<'\n';
        for(int i=0; i<50; i++){
            std::cout<<ch;
        }
        std::cout<<'\n';
    }
}

namespace sap{
    void print(char ch){
        std::cout<<'\n';
        for(int i=0; i<50; i++){
            std::cout<<ch;
        }
        std::cout<<'\n';
    }
}

int main(){
    
    sap::print('=');
    std::cout<<"Hello world"<<std::endl;
    sam::print('-');
    return 0;
}