
#include <iostream>
#include <vector>
using namespace std;

class Point
{
	double _x;
	double _y;
public:
    // Konstruktor mit Parametern
	Point(double x = 0.0, double y = 0.0);
	// Verschiebt einen Punkt
	void move(double dx, double dy);
	// gibt den Punkt auf der Konsole aus
	void print(bool nl = true);
};

// Implementierung Konstruktor
// Konstruktor Point
Point::Point(double x, double y) : _x(x), _y(y) {}

// Implementierung Methoden
// Methode: Punkt verschieben
void Point::move(double dx, double dy) {
    _x += dx;
    _y += dy;
}

// Methode: Punkt ausgeben
void Point::print(bool nl) {
    cout << "(" << _x << ", " << _y << ")";
    if (nl) {
        cout << endl;
    }
}

class Polygonline{
    vector<Point> _points;
public:
	// Konstruktor
	Polygonline();
	// Konstruktor mit Parameter
	Polygonline(Point& p);
	// gibt die Elemente des Polygons auf der Konsole aus
	void print(bool nl = true);
	// Hängt einen Punkt hinten an
	Polygonline& add_point(Point p);
	// Hängt einen zusätzlichen Polygon hinten an
	void append_polygonline(Polygonline& pl);
	// Verschiebt den gesamten Polygon
	void move(double dx, double dy);
};

// Implementierung Konstruktor
// Konstruktor Polygonline (leer)
Polygonline::Polygonline() {
}

// Konstruktor mit einem Startpunkt
Polygonline::Polygonline(Point& p) {
    // Fügt Element am Ende der Liste hinzu
    _points.push_back(p);
}

// Implementierung Methoden
// Methode: Punkt hinzufügen
Polygonline& Polygonline::add_point(Point p) {
    _points.push_back(p);
    // erlaubt Verkettung: a.add_point(...).add_point(...)
    return *this; 
}

// Methode: Polygonline anhängen
void Polygonline::append_polygonline(Polygonline& pl) {
    _points.insert(_points.end(), pl._points.begin(), pl._points.end());
}

// Methode: Alle Punkte verschieben
void Polygonline::move(double dx, double dy) {
    for (size_t i = 0; i < _points.size(); ++i) {
        _points[i].move(dx, dy);
    }
}

void Polygonline::print(bool nl){
	cout << "|";

    for (vector<Point>::size_type i = 0; i < _points.size(); ++i) {
        _points[i].print(false);
        if (i<_points.size()-1)
        {
            cout << " - ";
        }
    }

	cout << "|";

	if (nl)	{
		cout << endl;
	}
}



int main(int argc, char *argv[]) 
{
	Point p1(1, 1), p2(2, 2), p3(3, 3), p4(4, 4), p5(5, 5);
	Polygonline l1;
	Polygonline l2(p3);
	cout << "Ausgabe 1:" << endl;
	l1.print();
	l2.print();
	l1.add_point(p1).add_point(p2);
	l2.add_point(p4).add_point(p5);
	cout << "Ausgabe 2:" << endl;
	l1.print();
	l2.print();
	p2.move(0.5, 0.5);
	cout << "Ausgabe 3:" << endl;
	p2.print();
	l1.print();
	l2.print();
	l1.append_polygonline(l2);
	cout << "Ausgabe 4:" << endl;
	l1.print();
	l2.print();
	l1.move(0, 0.5);
	cout << "Ausgabe 5:" << endl;
	l1.print();
	l2.print();
	return 0;
}

