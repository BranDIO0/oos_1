
#include <iostream>
#include <string>
#include <vector>
#include <exception>
// Für ostringstream
#include <sstream>

using namespace std;

// Eigene Exceptionklasse "MyException"
// abgeleitet von Exception
class MyException : public exception {
    const char* _file;
    int _line;
    string _errorMessage;
    mutable string _whatMessage;
public:
    MyException(const char* file, int line, const string& errorMessage) : _file(file), _line(line), _errorMessage(errorMessage) {};

    char const* what() const noexcept override {
        if (_whatMessage.empty()) {
            ostringstream oss;
            oss << "Fehler '" << _errorMessage
                << "' aufgetreten in Datei " << _file
                << ", Zeile: " << _line << ".";
            _whatMessage = oss.str();
        }
        return _whatMessage.c_str();
    }

};

// Eigene Exceptionklasse "ElefantMeetsMouse"
// abgeleitet von MyException
class ElefantMeetsMouse : public MyException {
public:
    ElefantMeetsMouse(const char* file, int line, const string& msg) : MyException(file, line, msg) {}
};

// Klasse der Tiere
class Animal
{
    // Name des Tiers
    string _name;

public:
    // Konstruktor
    Animal()
    {
        cout << "Bitte Namen des Tieres eingeben: ";
        cin >> _name;
    };
    // virtuelle print-Funktion
    virtual void print(bool nl) const
    {
        cout << _name;
        if (nl)
        {
            cout << endl;
        }
    }
    virtual Animal *clone() const = 0;
};

// Klasse "Elefant"
// abgeleitet von Animal
class Elefant : public Animal {
public:
    Elefant() : Animal() {}

    Animal* clone() const override {
        return new Elefant(*this);
    }
};

// Klasse "Tiger"
// abgeleitet von Animal
class Tiger : public Animal {
public:
    Tiger() : Animal() {}

    Animal* clone() const override {
        return new Tiger(*this);
    }
};

// Klasse "Mouse"
// abgeleitet von Animal
class Mouse : public Animal {
public:
    Mouse() : Animal() {}

    Animal* clone() const override {
        return new Mouse(*this);
    }
};

class Zoo
{
    // Name des Zoos
    string _name;
    // Die Tiere werden in einem Vektor gespeichert
    vector<Animal *> animals;

public:
    // Konstruktor
    Zoo()
    {
        // Name zuweisen
        cout << "Bitte Name des Zoos eingeben: ";
        cin >> _name;
        
        if (_name.length() < 4) { 
            throw MyException(__FILE__, __LINE__ + 44, "Zooname zu kurz");
        }

        // Ansonsten, den 5. Buchstaben des Namens gross machen
        _name.at(4) = toupper(_name.at(4));
    }

    // Ein Tier dem Zoo hinzufuegen
    void add_animal(const Animal &animal)
    {
        // Wenn ein Elefant nach einer Maus eingefuegt wird, oder anders herum
        // dann Ausnahme werfen
        // Nutzen Sie die Praeprozessormakros __LINE__ und __FILE__
        if (!animals.empty()) {
        Animal* last = animals.back();

        // dynamic_cast wird verwendet, um sicher von einer Basisklasse (hier Animal) 
        // auf eine abgeleitete Klasse (z. B. Mouse) zu casten.
        // Gibt nullptr zurück, wenn das Objekt nicht diesen Typ hat.
        // Gibt einen gültigen Pointer zurück, wenn das Objekt tatsächlich dieses Typs ist.

        // Castet den letzten gespeicherten Tierzeiger im Zoo (Animal*) zu einem Mouse*.
        // Wenn erfolgreich lastIsMouse wird true, sonst false.
        bool lastIsMouse = dynamic_cast<Mouse*>(last) != nullptr;
        bool lastIsElephant = dynamic_cast<Elefant*>(last) != nullptr;
        // Castet die Referenz auf das neu hinzuzufügende Tier auf einen Mouse-Zeiger.
        // &animal gibt die Adresse, der Cast prüft, ob das Objekt eine Mouse ist.
        bool newIsMouse = dynamic_cast<const Mouse*>(&animal) != nullptr;
        bool newIsElephant = dynamic_cast<const Elefant*>(&animal) != nullptr;

            if ((lastIsMouse && newIsElephant) || (lastIsElephant && newIsMouse)) {
                throw ElefantMeetsMouse(__FILE__, __LINE__ + 41, "Elefant trifft auf Maus");
            }
        }

        // sonst Tier hinzufuegen
        animals.push_back(animal.clone());
    }

    // Alle Zootiere ausgeben
    void print() const
    {
        // HIER
        for(Animal* a : animals) {
            a->print(true);
        }

    }
};

int main(int argc, char *argv[])
{
    char choice;
    string name;

    // Ausnahmepruefung aktivieren
    // HIER
    try {
        Zoo zoo;
        do
        {
            cout << endl
                 << "Bitte Tierart auswaehlen:" << endl;
            cout << "1 = Elefant" << endl;
            cout << "2 = Tiger" << endl;
            cout << "3 = Maus" << endl;
            cout << "e = Ende mit Eingabe" << endl;
            cout << "Eingabe: ";
            cin >> choice;
            switch (choice)
            {
            case '1':
            {
                Elefant elefant = Elefant();
                zoo.add_animal(elefant);
                break;
            }
            case '2':
            {
                Tiger tiger = Tiger();
                zoo.add_animal(tiger);
                break;
            }
            case '3':
            {
                Mouse mouse = Mouse();
                zoo.add_animal(mouse);
                break;
            }
            case 'e':
                break;
            default:
                // Einen String als Ausnahme werfen
                throw string("Fehlerhafte Eingabe!"); 
            }

            cout << endl;
            zoo.print();
        } while (choice != 'e');
    }
    // Ausnahmen auffangen
    // Speziellste Ausnahme auffangen und ausgeben
    // Wenn ein Elefant nach einer Maus, 
    // oder eine Maus nach einem Elefanten eingefügt werden soll.
    catch (ElefantMeetsMouse &e)
    {
        cout << e.what() << endl;
    }
    // MyException auffangen und ausgeben
    // Wenn der eingegebene Name für den Zoo weniger als 4 Zeichen hat.
    catch (MyException& e) {
        cout << e.what() << endl;
    }
    // Alle anderen Standardausnahmen auffangen und ausgeben
    // fängt alle anderen Standardausnahmen wie z.B. Speicherfehler, Laufzeitfehler
    catch (exception& e) {
        cout << "Standardausnahme: " << e.what() << endl;
    }
    // Alle Strings auffangen und ausgeben
    // Wenn die Eingabe nicht 1, 2, 3 oder e ist.
    catch (string& s) {
        cout << s << endl;
    }
    // Alle anderen Ausnahmen auffangen
    catch (...) {
        cout << "Unbekannter Fehler aufgetreten." << endl;
    }
    
    
    return 0;
}

