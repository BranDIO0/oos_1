
#include <iostream>
#include <list>
#include <string>
#include <map>

using namespace std;

// Hier Exception implementieren
class OutOfStockException : public exception {
    string _message;
public:
    OutOfStockException(const string& product, int vorhanden, int angefragt) {
        _message = "Es sind " + to_string(vorhanden) + " Artikel vom Typ " + product +
                   " verfügbar. Es können nicht " + to_string(angefragt) + " Artikel verkauft werden.";
    }

    const char* what() const noexcept override {
        return _message.c_str();
    }
};

// Hier Interface implementieren 
class ISubscriber{
public:
    virtual void update(string) = 0;
    virtual ~ISubscriber() = default;
};

// Hier Klassen Customer und GoldCustomer implementieren
class Customer : public ISubscriber {
    static int _id_generator;
    int _id;  
public:
    Customer() {
        _id = ++_id_generator;
    }

    void update(string message) override {
        cout << "Customer " << _id << ": neue Nachricht verfügbar --> " << message << endl;
    }
};

class GoldCustomer : public ISubscriber {
    static int _id_generator;    
    int _id;                  
public:
    GoldCustomer() {
        _id = ++_id_generator;
    }

    void update(string message) override {
        cout << "GoldCustomer " << _id << ": neue Nachricht verfügbar --> " << message << endl;
    }
};


class Store
{
public:
    // Hier Methoden implementieren
    void subscribe(ISubscriber* subscriber) {
        _subscribers.push_back(subscriber);
    }

    void unsubscribe(ISubscriber* unsubscriber) {
        _subscribers.remove(unsubscriber);
    }

    void notify_subscribers(string name) {
        for(ISubscriber *i : _subscribers) {
            i->update(name);
        }
    }

    void deliver_products(string name, int bestand) {

        
        cout << "Vorrätige Artikel vom Typ " << name << ": " <<  _product_availability[name] << endl;
        cout << "Ausgelieferte Artikel vom Typ " << name << ": " << bestand << endl;
        bool war_leer = (_product_availability[name] == 0);
        _product_availability[name] += bestand;
        cout << "Neuer Bestand: " << _product_availability[name] << endl;

        if (war_leer) {
            notify_subscribers("Neue Artikel vom Typ " + name + " verfügbar.");
        }
    }

    void sell_products(string name, unsigned int menge) {
    unsigned int& lager = _product_availability[name]; // Referenz für Einfachheit

        // lager ist ein unsigned int (kann nie negativ sein)
        // menge ist ein int (kann negativ sein)
        // vergleich if (lager < menge), also unsigned vs. signed = unerwartetes verhalten
        if (lager < menge) {
            throw OutOfStockException(name, lager, menge);
        }

        cout << "Vorrätige Artikel vom Typ " << name << ": " << lager << endl;
        cout << "Verkaufte Artikel vom Typ " << name << ": " << menge << endl;
        lager -= menge;
        cout << "Neuer Bestand: " << lager << endl;

        if (lager == 0) {
            notify_subscribers("Artikel vom Typ " + name + " nicht mehr verfügbar");
        }
    }

private:
    list<ISubscriber *> _subscribers;
    map<string, unsigned int> _product_availability{{"iPhone", 0}, {"Galaxy", 5}};
};

int Customer::_id_generator = 100;
int GoldCustomer::_id_generator = 0;

void manage_store()
{
    try
    {
        Store *store = new Store;
        ISubscriber *customer_1 = new Customer();
        store->subscribe(customer_1);
        ISubscriber *customer_2 = new GoldCustomer();
        store->subscribe(customer_2);
        ISubscriber *customer_3 = new GoldCustomer();
        store->subscribe(customer_3);
        store->deliver_products("iPhone", 5);
        store->unsubscribe(customer_3);
        store->sell_products("iPhone", 3);
        ISubscriber *customer_4 = new Customer();
        store->subscribe(customer_4);
        store->deliver_products("iPhone", 5);
        store->sell_products("iPhone", 7);
        store->unsubscribe(customer_1);
        ISubscriber *customer_5 = new GoldCustomer();
        store->subscribe(customer_5);
        store->deliver_products("iPhone", 15);
        store->sell_products("Galaxy", 8);
    }
    catch (exception &e)
    {
        cout << e.what() << endl;
    }
    catch (...)
    {
        cout << "Ein unbekannter Fehler ist aufgetreten." << endl;
    }
}

int main(int argc, char *argv[])
{
    manage_store();
    return 0;
}

