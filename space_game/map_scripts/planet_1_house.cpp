#include <iostream>
#include <vector>
#include <string>
#include <tuple>

#include "../headers/utils.h"
#include "../headers/planet_1_house_safe.h"


using namespace std;

void planet_1_house(char input, vector<int>& playerPosition, string code) {
    string currentMap = "planet_1/planet_1_house/planet_1_house";
    vector<string> inventory = get_inventory();
    char ignoredChar;
    string msg;
   

    if (is_on_coordinate(playerPosition, 25, 5) or is_on_coordinate(playerPosition, 27, 5)) {
        int index = 0;
        bool in;
        while (index < inventory.size()) {
            if (inventory[index] == "key") in = true;
            index++;
        }
        if (!in) msg =  "You need a key!";
        else ignoredChar = '|';
    }
    
    playerPosition = move_player(currentMap, input, '@', playerPosition, ignoredChar);

    if (is_on_coordinate(playerPosition, 19, 1) or is_on_coordinate(playerPosition, 20, 1)) {
        int index = 0;
        bool in;
        while (index < inventory.size()) {
            if (inventory[index] == "boat") {
                in = true;
            }
            index++;
        }
        if (!in) {
            msg = "[E] take boat";
            if (input == 'e') {
                add_item_to_inventory("boat");
                msg = "";
            }
        }  
    }

    if (is_on_coordinate(playerPosition, 27, 1)) {
        int index = 0;
        bool in;
        while (index < inventory.size()) {
            if (inventory[index] == "magnifying_glass") {
                in = true;
            }
            index++;
        }
        if (!in) {
            msg = "[E] take magnifying glass";
            if (input == 'e') {
                add_item_to_inventory("magnifying_glass");
                msg = "";
            }
        }  
    }

    if (is_on_coordinate(playerPosition, 37, 2)) {
        int index = 0;
        bool in;
        while (index < inventory.size()) {
            if (inventory[index] == "rod") {
                in = true;
                msg = "safe opened";
            }
            index++;
        }
        if (!in) {
            msg = "[E] enter code";
            if (input == 'e') {
                if(open_code_field(code)) msg = "You received a fishing rod!";
            }
        }  
    }

    if (!msg.empty()) draw(currentMap, '@', playerPosition, msg);
}