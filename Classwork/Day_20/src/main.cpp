#include "stackClass.h"

int main(){
    int size;
    cout<<"Enter stack size: ";
    cin>>size;
    
    Stack <int>st;
    st.allocatesize(size);
    cout<<"Enter elements: ";
    for(int i=0; i<size; i++){
        int temp;
        cin>>temp;
        st.push(temp);
    }

    st.display();
    return 0;
}