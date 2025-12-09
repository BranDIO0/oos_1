import manager;
import worker;
#include <iostream>

int main()
{
    Manager m("Gerd", "Mayer", 1000.00);
    m.print();
    std::cout << "Gehalt: " << m.get_income() << std::endl << std::endl;
    
    Worker w("Jan", "Ehrler", 15.00, 40);
    w.print();
    std::cout << "Lohn: " << w.get_income() << std::endl;
    
    return 0;
}