#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <windows.h>
#include <conio.h>
#include <sstream>
#include <array>
#include <tuple>
#include <ctime>

#include "headers/utils.h"
#include "headers/home_menu.h"
#include "headers/check_files.h"
#include "headers/space.h"
#include "headers/planet_1.h"
#include "headers/planet_1_house.h"
#include "headers/planet_2.h"
#include "headers/planet_3.h"


using namespace std;

int main() {
    srand(time(0));
    clear();
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 2);
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    if (!check_files()) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 4);
            cout << "\033[1mDateien wurden nicht gefunden oder sind unvollständig!" << endl << "Bitte überprüfe, ob sich das Spiel im Spielordner befindet!\033[0m" << endl;
            cin.get();
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
            return 0;  
    }

    if (home_menu() == 1) {
        clear();
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
        return 0;
    }

    if (get_settings()[1][1] == "false") {
        std::ofstream datei("files/inventory.txt", ios::trunc);
        datei.close();
    }

    string currentMap = "space/space";
    string code = to_string((rand() % 9999) + 1000);

    vector<string> data;
    vector<array<string, 4>> entries;
    vector<char> chars;
    tie (data, entries, chars) = get_map_data(currentMap);
    char player = data[0][0];
    vector<int> playerPostition;
    playerPostition.push_back(stoi(data[1]));
    playerPostition.push_back(stoi(data[2]));

    draw(currentMap, player, playerPostition);

    bool run = true;
    while (run) {
        char input = _getch();

        if (input == 'q') {
            clear();
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
            run = false;
            return 0;
        }

        int index = 0;
        while (index < entries.size()) {
            if (is_on_coordinate(playerPostition, stoi(entries[index][0]), stoi(entries[index][1])) and input == 'e') {
                currentMap = entries[index][2];
                tie (data, entries, chars) = get_map_data(currentMap);
                player = data[0][0];
                playerPostition.clear();
                playerPostition.push_back(stoi(data[1]));
                playerPostition.push_back(stoi(data[2]));

                draw(currentMap, player, playerPostition);
            }
            index++;
        }
        vector<string> map = get_map(currentMap);


        if (currentMap == "space/space") space(input, playerPostition);

        if (currentMap == "planet_1/planet_1") planet_1(input, playerPostition);

        if (currentMap == "planet_1/planet_1_house/planet_1_house") planet_1_house(input, playerPostition, code);

        if (currentMap == "planet_2/planet_2") planet_2(input, playerPostition, code);

        if (currentMap == "planet_3/planet_3") planet_3(input, playerPostition);
    }
    return 0;
}