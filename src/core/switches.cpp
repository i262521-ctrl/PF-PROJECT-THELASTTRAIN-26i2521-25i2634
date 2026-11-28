#include "switches.h"
#include "util.h"

#include "physics.h"

#include <iostream>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <string>

using namespace std;

bool canUseLift1(int fromFloor, int toFloor) {
    bool going_up=(fromFloor == 1 && toFloor == 2);
    bool going_down=(fromFloor == 2 && toFloor == 1);

    return going_up||going_down;
}

bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft) {
    if (!lift2Operational) {
    return emergencyTripsLeft > 0;
    }

    return true;
}

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount) {
    bool hasKey= hasItem(inventory, inventoryCount, ENT_MASTER_KEY);

    return hasKey;
}

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES],
int& score) 
{

if (!hasItem(inventory, inventoryCount, ENT_FUSE)) 
return false;
    
removeItem(inventory, inventoryCount, ENT_FUSE);
objectives[OBJ_FUSE_INSTALLED] =true;
objectives[OBJ_LIFT2_ACTIVE] =true;
applyScoreDelta(score, SCORE_INSTALL_FUSE);
return true;
}

bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]) {
bool codeCorrect =(strcmp(enteredCode, "427")==0);
bool allCluesFound =objectives[OBJ_CLUE_4] && objectives[OBJ_CLUE_2] && objectives[OBJ_CLUE_7];

return codeCorrect&&allCluesFound;
}

