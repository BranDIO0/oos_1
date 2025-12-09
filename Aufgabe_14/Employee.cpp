#include "Employee.h"

#include <iostream>
using namespace std;

// Der Scope Operator gibt an das Employee der Konstruktur für die Klasse Employee ist
// Macht die Verbindung zwischen Deklaration (in der Header Datei) und Definition (in cpp Dateien)
// Nötig um namenskonflikte zu Vermeiden 
Employee::Employee(const string& f_n, const string& l_n) : _first_name(f_n), _last_name(l_n) {}

// Const hinter einer Methode bedeutet das Membervariablen nicht geändert werden
// Für mehr Klarheit und der Compiler achtet auch darauf
void Employee::print() const {
    cout << _last_name << ", " << _first_name << endl;
}

