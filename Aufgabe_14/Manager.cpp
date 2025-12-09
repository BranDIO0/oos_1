/* hier */
#include "Manager.h"

#include <iostream>
using namespace std;

// Der Scope Operator gibt an das Employee der Konstruktur für die Klasse Employee ist
// Macht die Verbindung zwischen Deklaration (in der Header Datei) und Definition (in cpp Dateien)
// Nötig um namenskonflikte zu Vermeiden 
Manager::Manager(const string& f_n, const string& l_n, double s) : Employee(f_n, l_n), _salary(s) {}

// Const hinter einer Methode bedeutet das Membervariablen nicht geändert werden
// Für mehr Klarheit und der Compiler achtet auch darauf
double Manager::get_income() const {
    return _salary;
}

void Manager::print() const {
    cout << "Manager: ";
    Employee::print();
}


