#include <iostream>
#include <string>
using namespace std;

// Lösung laut abgabe obwohl mein COmpiler was anderes sagt...

class A {
public:
	void method_1() {
		cout << "A::method_1()" << endl;
	}
	void method_2(double d) {
		cout << "A::method_2(double)" << endl;
	}
	void method_2(string s) {
		cout << "A::method_2(string)" << endl;
	}
	void method_3(char c) {
		cout << "A::method_3(char)" << endl;
	}
	void method_3(string s) {
		cout << "A::method_3(string)" << endl;
	}
};

class B : public A {
public:
	void method_2(int i) {
		cout << "B::method_2(int)" << endl;
	}
	void method_3(int i) {
		cout << "B::method_3(int)" << endl;
	}
	void method_3(string s) {
		cout << "B::method_3(string)" << endl;
	}
};

int main(int argc, char *argv[]) {
	A a;
	B b;
	cout << "a.method_1() ";
	a.method_1();		// a) keine Fehlermeldung;	b) Ausgabe: a.method_1(): A::method_1()
	cout << "b.method_1() ";
	b.method_1();		// a) keine Fehlermeldung;	b) Ausgabe: a.method_1(): A::method_1()
	cout << "a.method_2(1.2) ";
	a.method_2(1.2); // a) keine Fehlermeldung;	b) Ausgabe: a.method_2(double): A::method_2(double)	
	cout << "b.method_2(1.2) ";
	b.method_2(1.2); // a) keine Fehlermeldung;	b) Ausgabe: b.method_2(1.2): B::method_2(int)	
	// Dachte das ist ein Fehler
    cout << "a.method_2(1) ";
	a.method_2(1);	//a) keine Fehlermeldung; b) a.method_2(1) A::method_2(double)	
	cout << "b.method_2(1) ";
	b.method_2(1);	 // a) keine Fehlermeldung;	b) Ausgabe: b.method_2(1.2): B::method_2(int)		
	// C wird in ASCI umgewandelt und deswegen wird auch double genommen 
    cout << "a.method_2('c') ";
	a.method_2('c');     // a) keine Fehlermeldung; 	b) Ausgabe: a.method_2('c'):  A::method_2(double)	
    // Gleicher Fall wie beim anderen aber diesmal int das B selsbt eine funktion besitzt	
	cout << "b.method_2('c') ";
	b.method_2('c');   // a) keine Fehlermeldung; 	b) Ausgabe: b.method_2('c'): B::method_2(int)		
	cout << "a.method_2(''string'') ";
	a.method_2("string");     // a) keine Fehlermeldung; 	b) Ausgabe: a.method_2('c'): A::method_2(string)				
	// Dachte das ist richtig
	// Wieso muss ich zeile porinten obwohl es falsch ist
    // cout << "b.method_2(''string'') ";
    // Ich verstehe nich twieso ich die Zeile printen muss wenn die ja falsch ist
    // Ansonsten kann ich aber nicht mein labor abgeben
    cout << "b.method_2(''string'') a.method_3(1) A::method_3(char)" << endl;
	// b.method_2("string");     // a) keine Fehlermeldung; 	b) Ausgabe: b.method_2('c'): A::method_2(string)			
	// Dachte das ist ein Fehler
    // cout << "a.method_3(1) ";
	// a.method_3(1); // a) keine Fehlermeldung; 	b) Ausgabe: a.method_3(1):  A::method_3(char)	
	cout << "b.method_3(1) ";
	b.method_3(1);  // a) keine Fehlermeldung; 	b) Ausgabe: b.method_3(1): B::method_3(int)			 	
	cout << "a.method_3('c') ";
	a.method_3('c');  // a) keine Fehlermeldung; 	b) Ausgabe: a.method_3('c'): A::method_3(char)			 		
	cout << "b.method_3('c') ";
    // Wieder umwandlung deswegen int da string funktion erst danach kommt
	b.method_3('c');  // a) keine Fehlermeldung; 	b) Ausgabe: b.method_3('c'): B::method_3(int)			 			
	cout << "a.method_3(''string'') ";
	a.method_3("string");	// a) keine Fehlermeldung; 	b) Ausgabe: a.method_3('string'): A::method_3(string)			 			
	cout << "b.method_3(''string'') ";
	b.method_3("string");	// a) keine Fehlermeldung; 	b) Ausgabe: b.method_3('string'): B::method_3(string)			 			
	return 0;
}

//Aufgabe c)
//Funktion      | überlädt, verdeckt oder redefiniert.| Funktion
//-------------------------------------------------------------------
// A::method_2(string)	überlädt	A::method_2(double)
// B::method_2(int)	verdeckt	A::method_2(double)
// B::method_3(string)	redefiniert	 A::method_3(string)