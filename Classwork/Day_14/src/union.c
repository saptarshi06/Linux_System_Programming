#include <stdio.h>

union Employee
{
        int empid;
        float sal;
        char g;
        char empname[40];
        char empadd[100];
};


int main()
{

    union Employee emp1, emp2;

    printf("\nSizeof Employee: %d\n",sizeof(emp1));

    emp1.empid=1001;
    printf("\nID: %d",emp1.empid);
    strcpy(emp1.empname,"abc1");
    printf("\nName: %s",emp1.empname);


    printf("\n\n");

    return 0;

}