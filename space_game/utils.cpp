#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <windows.h>
#include <conio.h>
#include <sstream>
#include <array>
#include <tuple>
#include <iterator>


using namespace std;

string gameFiles = "./files/";
string mapFiles = gameFiles + "maps/";



void clear() {
    system("cls");
    return;
}


vector<array<string, 2>> get_settings() {
    int index = 0;
    int line = 0;
    vector<array<string, 2>> data;
    array<string, 2> currentData;
    string str;
    ifstream file(gameFiles + "settings.txt");


    while (getline(file, str)) {
        line++;
        stringstream ss(str);
        string item;

        while (getline(ss, item, ',')) {
            currentData[index] = item;
            index++;
        }
        data.push_back(currentData);
        index = 0;
    }
    return data;
}


tuple<vector<string>, vector<array<string, 4>>, vector<char>> get_map_data(string mapName) {
    vector<string> data;
    vector<array<string, 4>> entries;
    vector<char> chars;
    array<string, 4> entry;
    ifstream file(mapFiles + mapName + ".txt");
    string str;
    int index = 0;
    int line = 0;
    
    
    while (getline(file, str)) {
        line++;
        stringstream ss(str);
        string item;


        if (line <= 3) data.push_back(str);

        if (line == 4) {
            while (getline(ss, item, ',')) {
                chars.push_back(item[0]);
                index++;
            }
            index = 0;
        }
        if (line >= 5 and str[0] != '#') {
            while (getline(ss, item, ',')) {
                entry[index] = item;
                index++;
            }
            entries.push_back(entry);
            index = 0;
        }
    }
    return {data, entries, chars};
}


vector<string> get_map(string mapName) {
    string str;
    vector<string> data;
    ifstream file(mapFiles + mapName + ".txt");
    int line = 0;


    while (getline(file, str)) {
        line++;
        if(line >= 5 and str[0] == '#') data.push_back(str);
    }
    return data;
}


vector<string> get_map_asset_txt(string fileName) {
    string str;
    vector<string> data;
    ifstream file(mapFiles + fileName + ".txt");
    int line = 0;


    while (getline(file, str)) {
        line++;
        data.push_back(str);
    }
    return data;
}


vector<string> get_inventory() {
    string str;
    vector<string> data;
    ifstream file(gameFiles + "inventory.txt");
    int line = 0;


    while (getline(file, str)) {
        line++;
        data.push_back(str);
    }
    return data;
}


void add_item_to_inventory(string item) {
    vector<string> inventory = get_inventory();
    int index = 0;
    bool in;

    while (index < inventory.size()) {
        if (inventory[index] == "key") {
            in = true;
        }
        index++;
    }
    
    if (!in) {
        inventory.push_back(item);
        
        ofstream outputFile(gameFiles + "inventory.txt");
        ostream_iterator<string> outputIterator(outputFile, "\n");
        copy(inventory.begin(), inventory.end(), outputIterator);
    }
    return;
}


bool is_on_coordinate(vector<int> playerPosition, int x, int y) {
    if (playerPosition[0] == x and playerPosition[1] == y) return true;

    else return false;
}

bool is_on_char(string mapName, vector<int> playerPosition, char Char) {
    int x = playerPosition[0];
    int y = playerPosition[1];
    vector<string> map = get_map(mapName);

    if (map[y][x] == Char) {
        return true;
    } else return false;
}

void draw(string mapName, char player, vector<int> playerPosition, string extraMessage = "") {
    clear();

    int x = playerPosition[0];
    int y = playerPosition[1];
    vector<string> map = get_map(mapName);
    vector<string> data;
    vector<char> chars;
    vector<array<string, 4>> entries;
    int line = 0;
    int index = 0;

    tie (data, entries, chars) = get_map_data(mapName);

    
    while (line < map.size()) {
        if (line == y) {
            if (map[y][x] == '~') {
                string player = "(@)";
                map[line].replace(playerPosition[0] - 1, 3, player);
            }
            map[line][x] = player;
        }
        cout << map[line] + "\n";
        line++;
    }
    
    if (get_settings()[0][1] == "true") cout << "X: " + to_string(x) + "\nY: " + to_string(y) + "\n";

    if (!extraMessage.empty()) cout << extraMessage + "\n";

    while (index < entries.size()) {
        if (x == stoi(entries[index][0]) and y == stoi(entries[index][1])) cout << "[E] " + entries[index][3] + "\n";
        index++;
    }
    return;
}


vector<int> move_player(string mapName, char input, char player, vector<int> playerPosition, char ignoredChar) {
    int new_x = playerPosition[0];
    int new_y = playerPosition[1];
    vector<string> map = get_map(mapName);
    vector<string> data;
    vector<char> chars;
    vector<array<string, 4>> entries;
    bool can_go = true;
    int index = 0;

    tie (data, entries, chars) = get_map_data(mapName);


    if (input == 'w') new_y--;
    if (input == 'a') new_x--;
    if (input == 's') new_y++;
    if (input == 'd') new_x++;

    while (index < chars.size()) {
        if (map[new_y][new_x] != ignoredChar and map[new_y][new_x] == chars[index]) {
            can_go = false;
        }
        index++;
    }
    
    if (can_go) {
        playerPosition[0] = new_x;
        playerPosition[1] = new_y;
        draw(mapName, player, playerPosition);
    }
    return playerPosition;
}