#include <iostream>
#include <vector>

using namespace std;

class IComponent {
public:
    virtual int get_price() = 0;
    // virtuellen Destruktor 
    // damit bei der Arbeit mit Zeigern keine undefinierten Speicherprobleme auftreten.
    virtual ~IComponent() = default;
    // Add Methdde muss ins Interface wegen add bei der Box, nicht schön aber ist so
    virtual void add(IComponent* component) = 0;
};

class Product : public IComponent {
    int _price;
public:
    Product(int price) : _price(price) {}

    int get_price() {
        return _price;
    }

    void add(IComponent *ic) {
    }
};

class Box : public IComponent {
    vector<IComponent *> icv;
public:
    int get_price() {
        int sum = 0;
        for (IComponent* c : icv) {
            sum += c->get_price();  
        }
        return sum; 
    }

    void add(IComponent *ic) {
        icv.push_back(ic);
    }

};

// Funktion kennt nur Interface, ist also egal ob Produkt oder Box
void calculate_price(IComponent *component)
{
    cout << "Preis: " << component->get_price() << endl;
}

// Arbeitet nur mit IComponent
int main(int argc, char* argv[]) {

    cout << "Preisermittlung für ein einfaches Produkt: " << endl;
    IComponent *product = new Product(10);
    calculate_price(product);
    cout << endl;

    cout << "Preisermittlung für eine verschachtelte Box: " << endl;
    IComponent *outer_box = new Box;
    IComponent *inner_box_1 = new Box;
    IComponent *product_1 = new Product(10);
    IComponent *product_2 = new Product(5);
    IComponent *product_3 = new Product(4);
    inner_box_1->add(product_1);
    inner_box_1->add(product_2);
    IComponent *inner_box_2 = new Box;
    inner_box_2->add(product_3);
    outer_box->add(inner_box_1);
    outer_box->add(inner_box_2);
    calculate_price(outer_box);
    cout << endl;
    
    cout << "Preisermittlung für eine erweiterte verschachtelte Box: " << endl;
    IComponent *product_4 = new Product(7);
    inner_box_2->add(product_4);
    calculate_price(outer_box);
    cout << endl;

    return 0;
}

