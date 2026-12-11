#include <iostream>
#include <vector>
#include <string>
#include <tuple>

#include "../headers/utils.h"


using namespace std;

void planet_1(char input, vector<int>& playerPosition) {
    string currentMap = "planet_1/planet_1";

    
    playerPosition = move_player(currentMap, input, '@', playerPosition, ' ');
}