#include <iostream>
#include <conio.h>
#include <fstream>
#include <windows.h>
#include <sstream>
#include <string>
#include <vector>


using namespace std;

void show_menu() {
    system("cls");
    cout << "#################################\n";
    cout << "  Willkommen bei Space Explorer\n";
    cout << "#################################\n\n\n";
    cout << "[1] Spiel starten\n"
         << "[2] Steuerung\n"
         << "[3] Credits\n"
         << "[4] Beenden\n";
    return;
}


void open_file(string fileName) {
    int index = 0;
    int line = 0;
    bool show = true;
    string str;
    ifstream file("./files/" + fileName + ".txt");
    vector<string> data;


    while (getline(file, str)) {
        line++;
            data.push_back(str);
    }
    system("cls");
    while (index < data.size()) {
        cout << data[index] + "\n";
        index++;
    }

    cout << "\n[Q] zurück\n";

    while (show) {
        char input = _getch();
        
        if (input == 'q') {
            show_menu();
            return;
        }
    }
    return;
}


int home_menu() {
    show_menu();


    bool homeMenu = true;
    while (homeMenu) {
        char input = _getch();


        if (input == '1') return 0;

        if (input == '2') open_file("controls");

        if (input == '3') open_file("credits");

        //if (input == 4) open_file("settings");

        if (input == '4') return 1;
    }
    return 0;
}