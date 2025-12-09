#pragma once
#include <string>
using namespace std;

class Employee {
protected:
    string _first_name;
    string _last_name;

    public:
        Employee(const string& f_n, const string& l_n);
        virtual void print() const;
};