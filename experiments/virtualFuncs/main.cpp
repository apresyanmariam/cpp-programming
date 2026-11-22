#include <iostream>
#include <vector>

//abstract class with 2 pure virtual functions
class Employee{
    public:
    virtual void work() const = 0;
    virtual void salaryCounter() = 0;


    virtual ~Employee() = default; //delete from Employee* runs the derived destructor first, then this one

};

class Manager : public Employee{
    public:
    void work() const override{
        std::cout<<"manager is working\n";
    }
    void salaryCounter() override{
        std::cout<<"counts manager's salary\n";
    }

    void print(){
        std::cout<<"MANAGER\n";
    }
};

class Accountant : public Employee{
    public:
    void work() const override{
        std::cout<<"accountant is working\n";
    }
    void salaryCounter() override{
        std::cout<<"counts accountant's salary\n";
    }
};


int main(){
    Employee* manager = new Manager;
    Employee* accountant = new Accountant;
    manager->work(); //without virtual implementation works employee's function
    accountant->work();

    std::vector<Employee*> employees{manager, accountant};
    for(auto employee : employees){
        employee->salaryCounter();
        //employee->print(); //gives error - only available for manager

        //nullptr if cast is failed)
        if(auto m = dynamic_cast<Manager*>(employee)){
            m->print(); //accessing a non virtual function of manager
        }
    }


    delete manager;
    delete accountant;


    return 0;
}
