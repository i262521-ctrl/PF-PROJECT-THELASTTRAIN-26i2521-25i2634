#include "level.h"
#include "util.h"

#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <limits>

using namespace std;

// Modular implementation using primitive arrays for map parsing and verification


// ---------------------------------------------------------------
// getEntityName
// Converts an entity symbol (like '<' or ')') into a readable name.
// Uses a switch statement instead of a long if / else-if chain.
// ---------------------------------------------------------------
const char* getEntityName(char entitySymbol)
{
    const char* name = "Unknown Item";   // default if no case matches
switch (entitySymbol){
case ENT_MASTER_KEY:
name= "Master Key";
break;

case ENT_ENERGY_PACK:
name= "Energy Pack";
break;

case ENT_EMERGENCY_TOOLKIT:
name= "Emergency Toolkit";
break;

case ENT_FUSE:
name = "Fuse";
break;

case ENT_CAT:
name= "Cat";
break;

        case ENT_LIFT_PASS:
            name = "Lift Pass";
            break;

        case ENT_MEDICAL_KIT:
            name = "Medical Kit";
            break;

        case ENT_CAT_CARRIER:
            name = "Cat Carrier";
            break;

        case ENT_PASSENGER:
            name = "Injured Passenger";
            break;

        case ENT_EMERGENCY_CARD:
            name = "Emergency Access Card";
            break;

        case ENT_CONTROL_PANEL:
            name = "Control Panel";
            break;

        case ENT_CABINET_TRAIN_KEY:
            name = "Cabinet (Train Key)";
            break;

        case ENT_CLUE_4:
            name = "Clue Digit 4";
            break;

        case ENT_CLUE_2:
            name = "Clue Digit 2";
            break;

        case ENT_CLUE_7:
            name = "Clue Digit 7";
            break;

        case ENT_OBSERVATION_TOKEN:
            name = "Observation Token";
            break;

        default:
            name = "Unknown Item";
            break;
    }

    return name;
}


// ---------------------------------------------------------------
// loadBuildingMap
// Builds the whole building in memory:
//   1) clear every array
//   2) place doors / windows / locked door between neighbouring rooms
//   3) place items in their rooms
// All indexes below are 0-based, so "Floor 1, Room 2" is [0][1].
// ---------------------------------------------------------------
bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    int f = 0;
    int r = 0;
    int e = 0;

    // ---------- Step 1: clear connections ----------
    f = 0;
    while (f < NUM_FLOORS)
    {
        r = 0;
        while (r < ROOMS_PER_FLOOR - 1)
        {
            horizontalConn[f][r] = CONN_NONE;
            r++;
        }
        f++;
    }

    // ---------- Step 1b: clear entity counts and entity slots ----------
    f = 0;
    while (f < NUM_FLOORS)
    {
        r = 0;
        while (r < ROOMS_PER_FLOOR)
        {
            entityCounts[f][r] = 0;

            e = 0;
            while (e < MAX_ENTITIES_PER_ROOM)
            {
                roomEntities[f][r][e] = ENT_NONE;
                e++;
            }
            r++;
        }
        f++;
    }

    // ---------- Step 2: connections ----------
    // horizontalConn[floor][n] describes the link between room n+1 and room n+2

    // Floor 1
    horizontalConn[0][0] = CONN_WINDOW;        // Room 1 <-> Room 2
    horizontalConn[0][2] = CONN_DOOR;          // Room 3 <-> Room 4

    // Floor 2
    horizontalConn[1][0] = CONN_DOOR;          // Room 1 <-> Room 2
    horizontalConn[1][2] = CONN_DOOR;          // Room 3 <-> Room 4

    // Floor 3
    horizontalConn[2][0] = CONN_LOCKED_DOOR;   // Room 1 <-> Room 2 (needs Master Key)
    horizontalConn[2][1] = CONN_WINDOW;        // Room 2 <-> Room 3
    horizontalConn[2][2] = CONN_DOOR;          // Room 3 <-> Room 4

    // Floor 4
    horizontalConn[3][0] = CONN_WINDOW;        // Room 1 <-> Room 2
    horizontalConn[3][2] = CONN_DOOR;          // Room 3 <-> Room 4

    // Floor 5
    horizontalConn[4][0] = CONN_DOOR;          // Room 1 <-> Room 2
    horizontalConn[4][1] = CONN_DOOR;          // Room 2 <-> Room 3
    horizontalConn[4][2] = CONN_WINDOW;        // Room 3 <-> Room 4

    // ---------- Step 3: items ----------
    // Each item goes into the next free slot, then that room's count goes up by one.

    // Floor 1
    roomEntities[0][1][entityCounts[0][1]] = ENT_MASTER_KEY;
    entityCounts[0][1] = entityCounts[0][1] + 1;

    roomEntities[0][3][entityCounts[0][3]] = ENT_ENERGY_PACK;
    entityCounts[0][3] = entityCounts[0][3] + 1;

    // Floor 2
    roomEntities[1][2][entityCounts[1][2]] = ENT_EMERGENCY_TOOLKIT;
    entityCounts[1][2] = entityCounts[1][2] + 1;

    // Floor 3
    roomEntities[2][1][entityCounts[2][1]] = ENT_FUSE;
    entityCounts[2][1] = entityCounts[2][1] + 1;

    roomEntities[2][1][entityCounts[2][1]] = ENT_CLUE_4;
    entityCounts[2][1] = entityCounts[2][1] + 1;

    roomEntities[2][2][entityCounts[2][2]] = ENT_CAT;
    entityCounts[2][2] = entityCounts[2][2] + 1;

    roomEntities[2][3][entityCounts[2][3]] = ENT_LIFT_PASS;
    entityCounts[2][3] = entityCounts[2][3] + 1;

    roomEntities[2][3][entityCounts[2][3]] = ENT_CONTROL_PANEL;
    entityCounts[2][3] = entityCounts[2][3] + 1;

    // Floor 4
    roomEntities[3][0][entityCounts[3][0]] = ENT_PASSENGER;
    entityCounts[3][0] = entityCounts[3][0] + 1;

    roomEntities[3][1][entityCounts[3][1]] = ENT_MEDICAL_KIT;
    entityCounts[3][1] = entityCounts[3][1] + 1;

    roomEntities[3][1][entityCounts[3][1]] = ENT_EMERGENCY_CARD;
    entityCounts[3][1] = entityCounts[3][1] + 1;

    roomEntities[3][2][entityCounts[3][2]] = ENT_CLUE_2;
    entityCounts[3][2] = entityCounts[3][2] + 1;

    // Floor 5
    roomEntities[4][0][entityCounts[4][0]] = ENT_CLUE_7;
    entityCounts[4][0] = entityCounts[4][0] + 1;

    roomEntities[4][0][entityCounts[4][0]] = ENT_CABINET_TRAIN_KEY;
    entityCounts[4][0] = entityCounts[4][0] + 1;

    roomEntities[4][2][entityCounts[4][2]] = ENT_CAT_CARRIER;
    entityCounts[4][2] = entityCounts[4][2] + 1;

    roomEntities[4][3][entityCounts[4][3]] = ENT_OBSERVATION_TOKEN;
    entityCounts[4][3] = entityCounts[4][3] + 1;

    return true;
}


// ---------------------------------------------------------------
// loadInitialState
// Sets every starting value for a new game.
// ---------------------------------------------------------------
bool loadInitialState(const char* filename,  int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY],
int& inventoryCount,  bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
{
    // Player starts on floor 1, room 1
    playerFloor = 1;
    playerRoom = 1;

    // Starting resources
    energy = INITIAL_ENERGY;
    time = INITIAL_TIME;
    score = INITIAL_SCORE;

    // Empty the inventory: reset every slot, then set the count to zero
    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++)
    {
        inventory[i] = ENT_NONE;
    }
    inventoryCount = 0;

    // Player gets 3 emergency lift trips
    emergencyTripsLeft = 3;

    return true;
}


// ---------------------------------------------------------------
// validateStartingRoom
// A start position is valid only if the floor AND the room are in range.
// ---------------------------------------------------------------
bool validateStartingRoom(int startFloor, int startRoom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
    bool floorOk = true;
    bool roomOk = true;

    if (startFloor < 1 || startFloor > NUM_FLOORS)
    {
        floorOk = false;
    }

    if (startRoom < 1 || startRoom > ROOMS_PER_FLOOR)
    {
        roomOk = false;
    }

    if (floorOk && roomOk)
    {
        return true;
    }

    return false;
}
