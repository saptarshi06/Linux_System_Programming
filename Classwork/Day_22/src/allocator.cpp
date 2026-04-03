#include <iostream>
#include <vector>

using namespace std;

template <typename T>
class MyAllocator{
    public:
        using value_type = T;
        MyAllocator(){}
        template <class U>
        MyAllocator(const MyAllocator<U>&){}

        // Allocating memory
        T *allocate(size_t n){
            cout<<"Allocator- allocating "<<n<<" objects"<<endl;
            return static_cast<T*>(::operator new(n*sizeof(T)));
        }

        void deallocate(T *p, size_t n){
            cout<<"Allocator- deallocating "<<n<<" objects"<<endl;
            ::operator delete(p);
        }
};

int main(){
    vector<int , MyAllocator<int>> vec;
    vec.push_back(20);
    vec.push_back(40);
    vec.push_back(98);

    cout<<"Vector elements are-"<<endl;
    for(int val: vec){
        cout<<val<<" ";
    }
    cout<<endl;

    return 0;
}
