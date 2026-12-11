#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <array>

using namespace std;

extern string gameFiles;
extern string mapFiles;

void clear();

vector<array<string, 2>> get_settings();

tuple<vector<string>, vector<array<string, 4>>, vector<char>> get_map_data(string mapName);

vector<string> get_map(string mapName);

vector<string> get_map_asset_txt(string fileName);

vector<string> get_inventory();

void add_item_to_inventory(string item);

bool is_on_coordinate(vector<int> playerPosition, int x, int y);

bool is_on_char(string mapName, vector<int> playerPosition, char Char);

void draw(string mapName, char player, vector<int> playerPosition, string extraMessage = "");

vector<int> move_player(string mapName, char input, char player, vector<int> playerPosition, char ignoredChar = ' ');

#endif