#include <iostream>
#include <vector>
using namespace std;

int main() {
    int size = 0;
    double sum = 0; 

    cout << "Anzahl eingeben:" << endl; 
    cin >> size;

    vector<int> numbers(size); 

    for(int i = 0; i < size; i++) { 
        cout << "Zahl eingeben:" << endl;
        cin >> numbers[i]; 
    }

    for(int i = 0; i < size; i++) { 
        cout << "Zahl[" << i << "]: " << numbers[i] << endl;
        sum += numbers[i];
    }

    cout << "Durchschnitt: " << (sum / size) << endl;  // Leerzeichen und Gleitkomma-Division

    return 0;
}
