#include "Worker.h"
#include <iostream>
using namespace std;

// Der Scope Operator gibt an das Employee der Konstruktur für die Klasse Employee ist
// Macht die Verbindung zwischen Deklaration (in der Header Datei) und Definition (in cpp Dateien)
// Nötig um namenskonflikte zu Vermeiden 
Worker::Worker(const string& f_n, const string& l_n, double h_e, double h) : Employee(f_n, l_n), _hourly_earnings(h_e), _hours(h) {}

// Const hinter einer Methode bedeutet das Membervariablen nicht geändert werden
// Für mehr Klarheit und der Compiler achtet auch darauf
double Worker::get_income() const 
{
    return _hourly_earnings * _hours;
}

void Worker::print() const 
{
    cout << "Worker: ";
    Employee::print();
}