/*
Task 13: Lambda Expressions
Objective: Write a lambda expression to sort a vector<string>.
Steps:
• Create a vector<string> with some unsorted names.
• Use std::sort with a lambda to sort the names in descending order.
*/
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Bubble sort algorithm
auto sort = [](vector <string> &vec){
    for (size_t i=0; i<vec.size()-1; i++){
        for(size_t j=0; j<vec.size()-i-1; j++){
            if(vec[j] < vec[j+1]){
                swap(vec[j], vec[j+1]);
            }
        }   
    }  
};

int main(){
    vector <string> vc;
    vc.push_back("Shyam");
    vc.push_back("Kurt");
    vc.push_back("Chester");
    vc.push_back("Roses");
    vc.push_back("Mike");

    sort(vc);

    for(string val: vc){
        cout<<val<<" ";
    }
    cout<<endl;

    return 0;
}

/*
Output:
Shyam Roses Mike Kurt Chester 
*/