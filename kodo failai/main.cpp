#include <limits>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "studentas.h"
#include "skaiciavimai.h"
#include "ivestis.h"
#include "isvestis.h"
#include "generavimas.h"
#include "kategorijos.h"
#include "analize.h"
#include "testas.h"
#include "strategijos_testas.h"

using namespace std;

int main()
{
    srand((unsigned)time(0));
    cout << "Studentu pazymiu programa v3.0 (naudojama " << skaiciavimuVersija() << ")\n";
    vector<Studentas> s;
    int pasirink;
    do {
        cout << "\n----- MENIU -----\n";
        cout << "1 - Ivesti studentu duomenis ranka\n";
        cout << "2 - Generuoti studentu duomenis\n";
        cout << "3 - Duomenu nuskaitymas is failo\n";
        cout << "4 - Rodyti rezultatus\n";
        cout << "5 - Sugeneruoti 5 studentu sarasu failus\n";
        cout << "6 - Padalinti studentus i kategorijas\n";
        cout << "7 - Spartos analize\n";
        cout << "8 - Konteineriu testavimas (vector vs list)\n";
        cout << "9 - Rankinis ivedimas su adresais (vector arba list)\n";
        cout << "10 - Dalijimo strategiju palyginimas\n";
        cout << "11 - Abstrakcios klases Zmogus ir Rule of Three demonstracija\n";
        cout << "0 - Baigti darba\n";
        cout << "Pasirinkimas: ";
        cin >> pasirink;
        if (!cin) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Bandykite dar karta.\n";
            pasirink = -1;
            continue;
                    }
        switch (pasirink) {
            case 1:
                ivestiRankiniu(s);
                break;
            case 2:
                generuotiAtsitiktinai(s);
                break;
            case 3:
                nuskaitytiIsFailo(s);
                break;
            case 4: {
                cout << "Ka naudoti galutinio balo skaiciavimui?\n";
                cout << "1 - Vidurkis\n2 - Mediana\n3 - Abu\n";
                int pasirinkimas;
                cout << "Pasirinkimas: ";
                cin >> pasirinkimas;
                rodytiRezultatus(s, pasirinkimas);
                break;
            }
            case 5:
                generuotiVisusFailus();
                break;
            case 6:
                kategorijos(s);
                break;
            case 7:
                spartosAnalize();
                break;
            case 8:
                testuotiKonteinerius();
                break;
            case 9:
                rankinisSuAdresais();
                break;
            case 10:
                palygintiStrategijas();
                break;
            case 11:
                demonstruotiRuleOfThreeIrIO();
                break;
            case 0:
                cout << "Darbas baigtas.\n";
                break;
            default:
                cout << "Bandykite dar karta.\n";
        }
    } while (pasirink != 0);
    return 0;
}
