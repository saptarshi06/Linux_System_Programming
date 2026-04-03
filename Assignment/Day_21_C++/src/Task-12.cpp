/*
Task 12: STL Maps
Objective: Map students' names to their grades using an STL map.
Steps:
• Create an std::map from string to char representing names and grades.
• Insert some data into the map and print the contents.
*/
#include <iostream>
#include <map>

using namespace std;

int main(){
    map<string , char> StudentScores;
    StudentScores["Xyz"] = 'A';
    StudentScores["Abc"] = 'B';
    StudentScores["Dcf"] = 'C';
    StudentScores["Wacc"] = 'B';
    StudentScores["Ashwath"] = 'A';

    for (auto it = StudentScores.begin(); it != StudentScores.end(); ++it){
        cout << it->first << " - " << it->second << endl;
    }

    return 0;
}

/*
Output:
Abc - B    
Ashwath - A
Dcf - C    
Wacc - B   
Xyz - A    
*/