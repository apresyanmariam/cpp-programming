#include <iostream>
#include <vector>


struct Employee;

struct VTable{
    void (*work)(const Employee* self);
};

struct Employee{
    const VTable* vptr;
};



struct Manager{
    Employee base;
};


void manager_work(const Employee* self){
    std::cout << "Manager working\n";
}

const VTable manager_vtable{manager_work};


void work(const Employee* employee){
    employee->vptr->work(employee);
}



int main(){
    Manager manager{{&manager_vtable}};

    Employee* employee = &manager.base;

    work(employee);



    return 0;
}