
#include <iostream>
#include <string>
using namespace std;

// Name name und Wert val einer Instanzvariable ausgeben
void cell(string name, int value) {
	cout << "---------------------" << endl;
	cout << name << "= " << value << endl;
}

// Die Instanzvariablen raussuchen und ausgeben,
// die wegen virtuellen Basisklassen zusammenfallen
// Zeigt Instanzvriablen die aufgrund der Klassenstruktur die gleichen Werte haben

// names[] Ein Array von Strings, das die Namen der Instanzvariablen enthält
// p_values[] Ein Array von Zeigern auf die Werte dieser Instanzvariablen
// n Die Anzahl der Instanzvariablen
void search(string names[], int* p_values[], int n) {
    // Zustand von cout zwischenspeichern
	ios::fmtflags cout_flags = cout.flags();
	// Hilfsvariablen initialisieren
	int i = 0;
	int k = 0;
	string str = "";
	// cout für Ausgabe der Instanzvariablen konfigurieren
    // Hexadezimal ausgabe
    // Alles Groß geschrieben
	cout << hex << uppercase;
	// Schauen, ob Instanzvariable i (p_values[i])
	// evtl. mit Variable k (p_values[k]) zusammenfällt 
	while (i < n) {
		// Wenn Variable i+k und i+k+1 identisch ...
		if ((i + k < n - 1) && (p_values[i + k] == p_values[i + k + 1])) {
			// erhöhe k
			k++;
        } else {
			// andernfalls gib die zusammengefallenen Variablen 
			// auf einer Zeile aus
				// Text für Ausgabe zusammenstellen
			for (int m = i; m <= i + k; m++) {
				str += names[m] + " ";
			}
			// Text und Wert ausgeben
			cell(str, *p_values[i]);
			// Hilfsvariablen für nächste Prüfung zurücksetzen
			str = "";
			i += k + 1;
			k = 0;
		}
	}
	cout << "---------------------" << endl << endl;
	// Ursprünglicher Zustand von cout wieder herstellen
	cout.flags(cout_flags);
}

// Klassenhierarchie
// Die Parent/Basisklasse von dieser Aufgabe
class A {
public:
	int _a;
	A(int a = 0xA) : _a(a) {}
};

// virtuelle Kind/Abgeleiteteklasse von A
class B : virtual public A {
public:
	int _b;
	B(int a = 0xBA, int b = 0xB) : A(a), _b(b) {}
};

// normale Kind/Abgeleiteteklasse von B
class C1 : public B {
public:
	C1(int a = 0xC1A, int b = 0xC1B)
		: B(a, b) {}
};

// virtuelle Kind/Abgeleiteteklasse von B
class C2 : virtual public B {
public:
	C2(int a = 0xC2A, int b = 0xC2B)
		: B(a, b) {}
};

// virtuelle Kind/Abgeleiteteklasse von B
class C3 : virtual public B {
public:
	C3(int a = 0xC3A, int b = 0xC3B)
		: B(a, b) {}
};

// Initalisierungsliste um die Klasse A erweitert
// Da A Virtuell Vererbt wird an die abgleitete Klasse B muss spezifisch 
// durch virtuelle Vererbung wird A nicht automatisch von Konstruktoren der abgeleiteten Klasse Initalisiert 
// Es ist die aufgabe vom weitesten abgeleiteten Konstrutor A zu initalisiert  

class D1 : public C2, public C3 {
public:
    D1(int c2_a = 0xD1C2A, int c3_a = 0xD1C3A, 
        int c2_b = 0xD1C2B, int c3_b = 0xD1C3B)
        : A(0xD1A), C2(c2_a, c2_b), C3(c3_a, c3_b) {} // A explizit initialisieren

    void print() {
        cout << "D1::print() ..." << endl;
        string names[] = { "C2::a", "C3::a", "C2::b", "C3::b" };
        int* p_values[] = { &(C2::_a), &(C3::_a), &(C2::_b), &(C3::_b) };
        search(names, p_values, 4);
    }
};

class D2 : public C1, public C2, public C3 {
public:
    D2(int c1_a = 0xD2C1A, int c2_a = 0xD2C2A, int c3_a = 0xD2C3A,
        int c1_b = 0xD2C1B, int c2_b = 0xD2B, int c3_b = 0xD2B)
        : B(0xA, 0xD2B), C1(c1_a, c1_b), C2(c2_a, c2_b), C3(c3_a, c3_b) {}

    void print() {
        cout << "D2::print() ..." << endl;
        string names[] = { "C1::a", "C2::a", "C3::a", "C1::b", "C2::b", "C3::b" };
        int* p_values[] = { &(C1::_a), &(C2::_a), &(C3::_a), &(C1::_b), &(C2::_b), &(C3::_b) };
        search(names, p_values, 6);
    }
};

int main(int argc, char *argv[]) {
	D1 d1_object;
	D2 d2_object;
	d1_object.print();
	d2_object.print();
	return 0;
}

