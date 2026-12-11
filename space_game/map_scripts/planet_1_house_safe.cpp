#include <iostream>
#include <string>
#include <time.h>
#include <windows.h>

#include "../headers/utils.h"

using namespace std;

bool open_code_field(string code) {
    clear();
    cout << "Please enter the code to open the safe." << endl << endl << "Code: ";
    string in;
    cin >> in;
    
    if (in == code) {
        clear();
        add_item_to_inventory("rod");
        cout << "safe is beeing opened..." << endl;
        Sleep(1000);
        return 1;
    } else {
        clear();
        cout << "code wrong..." << endl;
        Sleep(1000);
    }
    return false;
}