#include <array>
#include <iostream>
using namespace std;

const unsigned int length = 10;

// Template-Funktion, die mit beliebigen Typen von Containern arbeitet (z. B. array<int>, array<char>, array<string>)
// Der Typ T1 steht dabei für den genauen Containertyp, den der Compiler beim Aufruf automatisch einsetzt.
template <typename T1>
T1 sort(T1 type1) {
    int n = type1.size(); // Ermittelt die Anzahl der Elemente im Container

    // Äußerer Schleifendurchlauf: Wiederholt den Sortiervorgang n-1 mal
    for (int i = 0; i < n - 1; i++) {
        // Innerer Schleifendurchlauf: Vergleicht benachbarte Elemente und tauscht sie ggf.
        for (int j = 0; j < n - i - 1; j++) {
            // Wenn das aktuelle Element größer ist als das nächste, tauschen wir sie
            if (type1[j] > type1[j + 1]) {
                swap(type1[j], type1[j + 1]); // Standardfunktion zum Vertauschen zweier Werte
            }
        }
    }

    return type1; // Gibt den sortierten Container zurück
}

int main(int argc, char *argv[]) 
{
    array<int,length> int_container = {10, 2, 7, 5, 8, 3, 4, 1, 9, 6};
    array<int, length> sorted_int_container = sort(int_container);

    for (size_t i = 0; i < sorted_int_container.size(); i++) {
        cout << i << ": " << sorted_int_container[i] << endl;
    }

    // Wird in ASCII umgewndelt
    // a = 97...
    array<char,length> char_container = {'j', 'm', 'e', 't', 'k', 'o', 'p', 's', 'a', 'f'};
    array<char, length> sorted_char_container = sort(char_container);

    for (size_t i = 0; i < sorted_char_container.size(); i++) {
        cout << i << ": " << sorted_char_container[i] << endl;
    }

    // Vergleicht Zeichen für Zeichen von Links nach Reachts bis ein Unterschied festgestellt wird
    // z.B. Im > Sommer da I im Ascii code größer als S ist
    // Apfel < Ananas weil p > n usw... 
    array<string,length> string_container = {"Im", "Sommer", "ist", "es", "meistens", "heiß", "und", "es", "regnet", "wenig."};
    array<string, length> sorted_string_container = sort(string_container);

    for (size_t i = 0; i < sorted_string_container.size(); i++) {
        cout << i << ": " << sorted_string_container[i] << endl;
    }
}