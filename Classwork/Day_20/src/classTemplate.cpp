#include <iostream>
using namespace std;

template <typename T>
class Array
{
    private:
        T *ptr;
        int size;
    public:
        Array(): ptr(nullptr), size(0){}
        void allocatesize(int v)
        {
            size = v;
            ptr = new T(size);
        }
        void setValues()
        {
            cout<<"Enter array values: ";
            for(int i=0; i<size; i++)
            {
                cin>>ptr[i];
            }
            cout<<"\n";
        }

        void display()
        {
            cout<<"Enterred array:";
            for(int i=0; i<size; i++)
            {
                cout<<ptr[i]<<" ";
            }
            cout<<"\n";
        }

        void sortAs()
        {
            cout<<"Array sorted"<<endl;
            for(int i=0; i<size-1; i++)
            {
                for(int j=0; j<size-i-1; j++)
                {
                    if(ptr[j] > ptr[j+1])
                    {
                        swap(ptr[j], ptr[j+1]);
                    }
                }
            }
        }
        ~Array()
        {
            delete []ptr;
        }
};

int main(){
    Array <float>arr;
    arr.allocatesize(5);
    arr.setValues();
    arr.display();
    arr.sortAs();
    arr.display();
    return 0;
}