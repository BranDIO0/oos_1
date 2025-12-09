#include "Product.h"
#include "Box.h"

#include <iostream>

using namespace std;

// Funktion kennt nur Interface, ist also egal ob Produkt oder Box
void calculate_price(IComponent *component)
{
    cout << "Preis: " << component->get_price() << endl;
}

// Arbeitet nur mit IComponent
int main(int argc, char* argv[]) {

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


    return 0;
}
