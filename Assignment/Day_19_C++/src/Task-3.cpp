/*
Task 3: Implement Operator Overloading
Objective: Overload the + operator to add two Point objects.
Steps:
• Define a Point class with x and y coordinates.
• Overload the + operator to add two Point objects.
*/

#include <iostream>
using namespace std;

class Point
{
    int x;
    int y;
    public:
        Point(int x1=0, int y1=0): x(x1), y(y1){}
        void display(){
            cout<<"Added two points"<<endl;
            cout<<"X coordinate: "<<x<<endl;
            cout<<"Y coordinate: "<<y<<endl;
        }
        Point operator + (Point &other)
        {
            return Point(x+other.x, y+other.y);
        }
};

int main(){
    Point pt1(2,5);
    Point pt2(10,20);
    Point p3 = pt1 + pt2;
    p3.display();

    return 0;
}

/*
Output:
Added two points
X coordinate: 12
Y coordinate: 25
*/