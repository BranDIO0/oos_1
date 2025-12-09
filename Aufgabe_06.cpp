#include <string>
#include <iostream>
using namespace std;

class Student {
    string _name;
    string _first_name;

    public:
        
        Student(string name, string first_name) {
            _name = name;
            _first_name = first_name;
            cout << "Parametrisierter Konstruktor Student: " << get_first_name() << " " << get_name() << endl;
        }

        ~Student() {
            cout << "Destruktor Student: "  << get_first_name() << " " << get_name() << endl;
        }

        string get_name() {
            return this->_name;
        }

        string get_first_name() {
            return this->_first_name;
        }

        void print() {
            cout << "print() ohne Parameter; Student: " << get_first_name() << " " << get_name() << endl;
        }

        void print(bool endl) {
            cout << "print() mit Parameter; Student: " << get_first_name() << " " << get_name();
            if(endl) {
                 cout << "\n"; 
            }
        }
};

class Employee {
    string _name;
    string _first_name;

    public:
        Employee() {
            _name = "Mustermann";
            _first_name = "Erika";            
            cout << "Parametrisierter Konstruktor Employee: " << get_first_name() << " " << get_name() << endl;
            cout << "Standardkonstruktor Employee: " << get_first_name() << " " << get_name() << endl;
        }
        
        // Als Referenz übergebn ansonsten wird altes Objekt zerstört
        Employee(Student& student) {
            _name = student.get_name();
            _first_name = student.get_first_name();
            cout << "Konvertierungskonstruktor Employee: " << get_first_name() << " " << get_name() << endl;
        }

        ~Employee() {
            cout << "Destruktor Employee: "  << get_first_name() << " " << get_name() << endl;
        }

        string get_name() {
            return this->_name;
        }

        string get_first_name() {
            return this->_first_name;
        }

        void print() {
            cout << "print() ohne Parameter; Mitarbeiter: " << get_first_name() << " " << get_name() << endl;
        }

        void print(bool endl) {
            cout << "print() mit Parameter; Mitarbeiter: " << get_first_name() << " " << get_name();
            if(endl) { 
                cout << "\n"; 
            }
        }

};

int main(int argc, char *argv[])
{
    Student stud_mustermann = Student("Mustermann", "Max");
    Employee empl_mustermann = Employee(stud_mustermann);
    Employee mit_default = Employee();
    stud_mustermann.print();
    stud_mustermann.print(true);
    empl_mustermann.print();
    mit_default.print();
    Student *p_stud_mustermann = nullptr;
    cout << "Block wird betreten" << endl;
    {
        p_stud_mustermann = new Student("Mustermann", "Markus");
        p_stud_mustermann->print(true);
    }
    cout << "Block wurde verlassen" << endl;
    delete p_stud_mustermann;
    return 0;
}