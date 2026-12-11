#include <iostream>
#include <vector>
#include <string>
#include <tuple>
#include <time.h>
#include <windows.h>

#include "../headers/utils.h"


using namespace std;

void planet_3(char input, vector<int>& playerPosition) {
    srand(time(0));
    string currentMap = "planet_3/planet_3";
    vector<string> map = get_map(currentMap);
    vector<string> inventory = get_inventory();
    string msg;
    char ignoredChar;

    
    int index = 0;
    bool in = false;
    while (index < inventory.size()) {
        if (inventory[index] == "boat") in = true;
        index++;
    }
    if (in) ignoredChar = '~';

    playerPosition = move_player(currentMap, input, '@', playerPosition, ignoredChar);

    for (int px = -1; px <= 1; px++) {
        for (int py = -1; py <= 1; py++) {
            index = 0;
            in = false;
            while (index < inventory.size()) {
                if (inventory[index] == "boat") in = true;
                index++;
            }
            if (!in and (px == 0 or py == 0) and map[playerPosition[1] + px][playerPosition[0] + py] == '~') msg = "Du brauchst ein Boot!";
        }
    }
    
    if (is_on_coordinate(playerPosition, 9, 6)) {
        index = 0;
        in = false;
        while (index < inventory.size()) {
            if (inventory[index] == "key") {
                in = true;
            }
            index++;
        }
        if (!in) {
            msg = "[E] Schlüssel aufsammeln";
            if (input == 'e') {
                add_item_to_inventory("key");
                msg = "";
            }
        }  
    }

    if (is_on_char(currentMap, playerPosition, '~')) {
        index = 0;
        in = false;
        while (index < inventory.size()) {
            if (inventory[index] == "rod") {
                in = true;
            }
            
            index++;
        }
        if (in) {
            msg = "[E] Angeln";
            if (input == 'e' and ((rand() % 9) + 1) == 1) {
                add_item_to_inventory("metal");
                msg = "Du hast ein Stück Metall gefunden!";
            }
        }  
    }

    if (!msg.empty()) draw(currentMap, '@', playerPosition, msg);
}