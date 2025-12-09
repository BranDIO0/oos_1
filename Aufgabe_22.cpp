#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
    double d = 1.234;
    cout << " Nr Oct  Hex String  Fixed     Scientific" << endl;
    for (int k = 1; k < 11; k++)
    {
        // Spalte 1: Nummer
        cout << setw(3) << dec << k;

        // Spalte 2: Oktal
        //cout << " " << setfill('0') << setw(3) << oct << k << setfill(' '); 
        ostringstream oss;
        oss << oct << k;
        string octStr = oss.str();
        // if (octStr.length() == 1) octStr = "0" + octStr;
        octStr = "0" + octStr;
        cout << " " << setw(3) << octStr;

        // Spalte 3: Hexadezimal mit Prefix
        cout << setw(5) << nouppercase << showbase << hex << k;

        // Spalte 4: String aus Sternen + Pluszeichen
        cout << setw(8) << string(k % 5 + 1, '*') + string(7 - (k % 5 + 1), '+');

        // Spalte 5: Vorzeichen
        cout << " " << (d >= 0 ? "+" : "-") << setw(8) << fixed << setprecision(3) << abs(d);

        // Spalte 6: Wissenschaftliche Notation
        cout << " " << setw(10) << scientific << uppercase << setprecision(3) << d;

        // Zurücksetzen von Formatierungen für nächsten Durchlauf
        cout << endl;

        // Update Wert
        d *= -2;
    }

    return 0;
}
