#include <string>
#include <iostream>
using namespace std;

class Point {
    double _x;
    double _y;

    public:

        Point() {
            _x = 0.0;
            _y = 0.0;
        }

        void set_x(double x) { this->_x = x; }
        void set_y(double y) { this->_y = y; }

        double get_x() { return this->_x; }
        double get_y() { return this->_y; }

        void move(double x, double y) {
            this->_x += x;
            this->_y += y;
        }

        void print(bool end = true) {
            cout << "(" << get_x() << ", " << get_y() << ")";
            if(end) { cout << endl; }
        }
};

class Circle {
    Point _centre;
    double _radius;

    public:

        Circle(Point point) {
            _centre = point;
            _radius = 1;
        }

        void set_centre(Point point) { this->_centre = point; }
        void set_radius(double radius) { this->_radius = radius; }

        void move(double x, double y) {
            _centre.set_x(_centre.get_x() + x);
            _centre.set_y(_centre.get_y() + y);
        }

        void print(bool end = true) {
            cout << "[(" << _centre.get_x() << ", " << _centre.get_y() << "), " << _radius << "]";
            if(end) { cout << endl; }
        }

};

int main(int argc, char *argv[])
{
	Point p;
	Circle c(p);
	cout << "Ausgabe 1:" << endl;
	p.print();
	c.print();
	p.set_x(1.1);
	p.set_y(2.2);
	c.set_centre(p);
	c.set_radius(3.3);
	cout << "Ausgabe 2:" << endl;
	p.print(false);
	cout << " == (" << p.get_x() << ", " << p.get_y() << ")"
		<< endl;
	c.print();
	p.move(1.0, 1.0);
	c.move(2.0, 2.0);
	cout << "Ausgabe 3:" << endl;
	p.print();
	c.print();
	return 0;
}