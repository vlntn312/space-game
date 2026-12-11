#include <iostream>
#include <vector>
#include <string>
#include <tuple>

#include "../headers/utils.h"


using namespace std;

void planet_2(char input, vector<int>& playerPosition, string code) {
    string currentMap = "planet_2/planet_2";
    vector<string> inventory = get_inventory();
    string msg;
    char ignoredChar;


    playerPosition = move_player(currentMap, input, '@', playerPosition, ignoredChar);

    if (is_on_coordinate(playerPosition, 35, 3)) {
        int index = 0;
        bool in;
        while (index < inventory.size()) {
            if (inventory[index] == "magnifying_glass") {
                in = true;
            }
            index++;
        }
        if (in) {
            draw(currentMap, '@', playerPosition, "[E] Notiz lesen");
            if (input == 'e') {
                    clear();

                    int line = 0;
                    vector<string> note = get_map_asset_txt("planet_2/note");
                    while (line < note.size()) {
                        if (line == 3) {
                            note[line].replace(19, 4, code);
                        }
                        cout << note[line] + "\n";
                        line++;
                    }
                    cout << "\n\n[ENTER] zurück" << endl;
            }
        } else draw(currentMap, '@', playerPosition, "Du brauchst eine Lupe um die Notiz zu lesen!");
    }
    return;
}