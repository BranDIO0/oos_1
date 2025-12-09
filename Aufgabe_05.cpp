
#include<iostream>
using namespace std;

// hier die Klasse Punkt implementieren
class Point {
    public:
        Point(double x = 0.0, double y = 0.0) : x(x), y(y) {}
    
        void set_x(double x) { this->x = x; }
        void set_y(double y) { this->y = y; }

        double get_x() const { return x; }
        double get_y() const { return y; }
    
        void print() const {
            cout << "print-Methode:" << endl;
            cout << "X = " << x << endl;
            cout << "Y = " << y << endl;
        }
    
    private:
        double x;
        double y;
};

int main(int argc, char* argv[]) {
    Point p;
    p.set_x(1);
    p.set_y(10.5);
    p.print();
    p.set_x(5);
    cout << "X ohne print(): " << p.get_x() << endl;
    cout << "Y ohne print(): " << p.get_y() << endl;
    return 0;
}

