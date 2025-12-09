#include "Employee.h"

#include <iostream>
#include <string>
using namespace std;

/* HIER */

Employee::Employee(const string f_n, const string l_n) : _first_name(f_n), _last_name(l_n)
{
    /* HIER */
}
void Employee::print() const
{
    cout << _last_name << ", " << _first_name << endl;
}