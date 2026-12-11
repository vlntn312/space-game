#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <windows.h>

using namespace std;



bool check_files() {
    string gameFiles = "files/";
    vector<string> files = {"controls", "credits", "inventory", "settings", "maps/planet_1/planet_1", "maps/planet_1/planet_1_house/planet_1_house", "maps/planet_2/note", "maps/planet_2/planet_2", "maps/planet_3/planet_3", "maps/space/space"};
    int index = 0;
    bool missingFile = false;

    while (index < files.size()) {
        
        ifstream file(gameFiles + files[index] + ".txt");

        if (!file) {
            missingFile = true;
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 4);
        }
        index ++;
    }

    if (missingFile) {
        return false;
    } else {
        return true;
    }
}