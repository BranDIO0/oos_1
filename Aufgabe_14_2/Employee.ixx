// Moduldefinition (C++20 Feature)
// Die Zeile 'module;' zeigt an, dass der folgende Code zu einem Modul gehört.
// Module sind eine neue Art, Code in C++ zu organisieren und zu teilen.

module;

// Einbinden der Bibliotheken, die für die Funktionalität benötigt werden
#include <iostream>  // Für die Ein- und Ausgabe
#include <string>    // Für die Nutzung von std::string

// Exportieren des Moduls 'employee'
// Das erlaubt anderen Übersetzungseinheiten, auf die in diesem Modul definierten Klassen und Funktionen zuzugreifen.
export module employee;

// Definition der Klasse Employee, die exportiert wird, sodass sie außerhalb dieses Moduls genutzt werden kann
export class Employee 
{
    // Private Membervariablen zur Speicherung der Vor- und Nachnamen des Mitarbeiters
    std::string _first_name;  // Speichert den Vornamen des Mitarbeiters
    std::string _last_name;   // Speichert den Nachnamen des Mitarbeiters

public:
    // Konstruktor der Klasse Employee
    // Initialisiert ein Employee-Objekt mit gegebenem Vor- und Nachnamen
    Employee(const std::string& f_n, const std::string& l_n)
        : _first_name(f_n), _last_name(l_n) // Initialisierung der Membervariablen
    {
    }

    // Methode zur Ausgabe der Mitarbeiterinformationen
    // Gibt den Nachnamen und den Vornamen in der Form 'Nachname, Vorname' aus
    void print() const
    {
        std::cout << _last_name << ", " << _first_name << std::endl;
    }
};