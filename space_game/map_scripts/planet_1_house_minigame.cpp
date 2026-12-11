#include <iostream>
#include <string>
#include <time.h>
#include <windows.h>

#include "../headers/utils.h"

using namespace std;

bool open_code_field(string code) {
    clear();
    cout << "Bitte gib den Code ein um den Tresor zu öffnen." << endl << endl << "Code: ";
    string in;
    cin >> in;
    
    if (in == code) {
        clear();
        add_item_to_inventory("rod");
        cout << "Tresor wird geöffnet..." << endl;
        Sleep(1000);
        return 1;
    } else {
        clear();
        cout << "Code falsch" << endl;
        Sleep(1000);
    }
    return false;
}