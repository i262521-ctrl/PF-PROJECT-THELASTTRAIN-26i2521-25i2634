#include "physics.h"
#include "util.h"
#include <cstring>

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                         char& outConnType) {
    outConnType = CONN_NONE;
    if (fromF < 1 || fromF > NUM_FLOORS || toF < 1 || toF > NUM_FLOORS) return false;

    // Same floor horizontal connection
    if (fromF == toF) {
        if (fromR == toR) return true; // Already there
        int minR = (fromR < toR) ? fromR : toR;
        outConnType = horizontalConn[fromF - 1][minR - 1];
        return outConnType != CONN_NONE && outConnType != CONN_SOLID_WALL;
    }

    
    if (fromR == 2 && toR == 2) { outConnType = 'L'; return true; } // Lift 1
    if (fromR == 4 && toR == 4) { outConnType = '2'; return true; } // Lift 2
    if (fromR == 1 && toR == 1) { outConnType = 'S'; return true; } // Stairs

    return false;
}

bool canTraverse(int targetFloor, int targetRoom, char connType,
                 const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                 int emergencyTripsLeft, bool lift2Operational) {
    if (connType == CONN_LOCKED_DOOR) {
        return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
    }
    if (connType == '2') { // Lift 2
        if (lift2Operational) return true;
        return emergencyTripsLeft > 0 && hasItem(inventory, inventoryCount, ENT_EMERGENCY_CARD);
    }
    return true;
}

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime) {
    energy = clampInt(energy + deltaEnergy, 0, MAX_ENERGY);
    time = clampInt(time + deltaTime, 0, MAX_TIME);
}

void applyScoreDelta(int& score, int deltaScore) {
    score += deltaScore;
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol) {
    for (int i = 0; i < inventoryCount; ++i) {
        if (inventory[i] == itemSymbol) return true;
    }
    return false;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol) {
    if (inventoryCount >= MAX_INVENTORY_CAPACITY) return false;
    inventory[inventoryCount++] = itemSymbol;
    return true;
}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol) {
    for (int i = 0; i < inventoryCount; ++i) {
        if (inventory[i] == itemSymbol) {
            for (int j = i; j < inventoryCount - 1; ++j) {
                inventory[j] = inventory[j + 1];
            }
            inventoryCount--;
            return true;
        }
    }
    return false;
}