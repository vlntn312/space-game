#include <iostream>
#include <vector>
#include <string>
#include <tuple>

#include "../headers/utils.h"


using namespace std;

void space(char input, vector<int>& playerPosition) {
    string currentMap = "space/space";


    playerPosition = move_player(currentMap, input, '&', playerPosition);
}