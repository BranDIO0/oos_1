#include <iostream>
using namespace std;

class Date {
	
friend ostream & operator<<(ostream&, const Date&);

private:
	int _day, _month, _year;
    // Von der Aufgabe bereits
    static const int daysInMonth = 30;
    static const int daysInYear = 12;

public:
	// Konstruktur, initalisierung mit einer Initalisierungsliste
    Date(int day = 0, int month = 0, int year = 0) : _day(day), _month(month), _year(year) {}

    // Überladung vom + Operator für die Klasse Date
	Date operator+(int days) {
        // Es wird der This Pointer Dereferenziert um auf das Objekt und nicht nur auf die Adresse zu zeigen
        Date newDate = *this;

        for(int i = 0; i < days; i++) {
            newDate._day += 1;
            
            // Tage schon über 30?
            if(newDate._day > daysInMonth) {
                // Wird wieder auf Tag 1 gesetzt
                newDate._day = 1;
                // Monate wird um 1 erhöht
                newDate._month += 1;
                // Monat größer als 12?
                if(newDate._month > daysInYear) {
                    // Monate auf 1 gesetzt
                    newDate._month = 1;
                    // Jahr um 1 erhöht
                    newDate._year += 1;
                }
            }
        }

        return newDate;
        
    }

};


// Überladung vom << Operator
// Funktion ist als Freund der Klasse deklaiert und hat deswegen zugriff auf die privaten Membervariablen
// Wird als Referenz übergeben somit wird keine neue Kopie vom Objekt erstellt 
// Ist auch effizienter für den Zugriff auf den Operator
ostream& operator<<(ostream& os, const Date& date) {
    os << date._day << "." << date._month << "." << date._year;
    return os;
}

int main(int argc, char *argv[])
{
    Date begin_task = Date(26,10,2023);
    cout << "Die Aufgabe beginnt am " << begin_task << endl;
    Date end_task = begin_task + 6;
    cout << "Die Aufgabe endet am " << end_task << endl;
    Date one_year_and_one_month_later = begin_task + 390;
    cout << "Ein Jahr und ein Monat nach Aufgabenbeginn ist der " << one_year_and_one_month_later << endl;
    Date three_years_and_eleven_months_later = begin_task + 1410;
    cout << "Drei Jahre und 11 Monate nach Aufgabenbeginn ist der " << three_years_and_eleven_months_later << endl;
}

