#include <string>
#include <iostream>
using namespace std;

class Customer {
    static int _s_count;
    static int _s_id_generator;

    string _name;
    string _locatione;

    int _id;
    int _age;
    int _transaction_count;

    double _buisness_done;

    public:

    Customer(string name, int age, string location) {
        // Speichern von den Parametern in Variablen
        _name = name;
        _locatione = location;
        _age = age;

        // Neue Werte für die static Variablen
        _s_count++;
        _s_id_generator++;

        // Standartwerte der Variablen setzen
        _id = _s_id_generator;
        _transaction_count = 0;
        _buisness_done = 0.0;
    }

    ~Customer() {
        _s_count--;
    }

    static int get_s_count() {
        return _s_count;
    }

    void print() {
        cout << "Kunde " << _name << " aus " << _locatione << " (ID = " << _id << ", " << _age << " Jahre) hatte " << _transaction_count << " Transaktion(en) und " << _buisness_done << " Euro Umsatz" << endl;
    }

    void do_business(double value) {
        _transaction_count++;
        _buisness_done += value;
    }

};

// Initalisierung außerhalb der Klasse
int Customer::_s_count = 0;
int Customer::_s_id_generator = 0;

int main(int argc, char *argv[]) {
    Customer peter = Customer("Peter", 17, "Stuttgart");
	Customer simon = Customer("Simon", 23, "Heilbronn");
    peter.~Customer();
	Customer micheal = Customer("Michael", 21, "Karlsruhe");
	Customer claudia = Customer("Claudia", 30, "Nagold");
    std::cout << "Anzahl Kunden: " << Customer::get_s_count() << std::endl;
	simon.do_business(230);
	simon.do_business(400);
	claudia.do_business(1000);
	micheal.do_business(199);
	simon.do_business(3.99);
	simon.print();
	micheal.print();
	claudia.print();
    claudia.~Customer();
    std::cout << "Anzahl Kunden: " << Customer::get_s_count() << std::endl;
	return 0;
}