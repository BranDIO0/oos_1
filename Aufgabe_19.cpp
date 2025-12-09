#include <iostream>
#include <vector>
#include <array>
using namespace std;

// Meal ist eine abstrakte Klasse
// Weil Sie mindestens eine virtuelle Methode enthält
// Methode ist nicht vollständig sonern ein Bauplan
// Die Methode ist nur deklariert, aber nicht implementiert.
// Du kannst von einer abstrakten Klasse kein Objekt direkt erstellen.
class Meal {
    public:
    virtual void add_topping(string name) = 0;
    virtual void prepare() = 0;
};

class Pizza : public Meal {

    string _name;
    vector<string> toppings;

    public:
        Pizza(string name) : _name(name) {}

        void add_topping(string typ) override {
            toppings.push_back(typ);
        }

        void prepare() override {
            cout << "Pizza " << _name << ". Pizzaboden, belegt mit:" << endl;

            for (const string& topping : toppings) {
                cout << "- " << topping << endl;
            }
        }
};

class Burger : public Meal {

    string _name;
    vector<string> toppings;

    public:
        Burger(string name) : _name(name) {}

        void add_topping(string typ) override {
            toppings.push_back(typ);
        }

        void prepare() override {
            cout << _name << ". Brötchen mit:" << endl;
            
            for (const string& topping : toppings) {
                cout << "- " << topping << endl;
            }
        }
};

int main(int argc, char* argv[])
{
    Pizza *mista = new Pizza("Mista");
    mista->add_topping("Salami");
    mista->add_topping("Pilzen");
    // Polymorphismus
    // Es kann über einen Zeiger oder Referenz auf die Basisklasse (Meal*) 
    // unterschiedliche Methodenaufrufe zur Laufzeit ausführen, 
    // je nachdem, welche abgeleitete Klasse (Pizza, Burger) dahintersteckt.
    Meal *hawaii = new Pizza("Hawaii");
    hawaii->add_topping("Schinken");
    hawaii->add_topping("Ananas");
    Burger *hamburger = new Burger("Hamburger");
    hamburger->add_topping("Hackfleisch");
    Meal *cheesburger = new Burger("Cheesburger");
    cheesburger->add_topping("Hackfleisch");
    cheesburger->add_topping("Käse");
    array<Meal *, 4> menu = {mista, hawaii, hamburger, cheesburger};
    for (Meal *g : menu)
    {
        g->prepare(); //*[1]
    }
    return 0;
}