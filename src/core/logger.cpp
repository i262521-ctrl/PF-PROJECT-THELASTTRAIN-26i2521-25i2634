#include "logger.h"
#include "util.h" 
#include <fstream>
#include <iostream>

bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    std::ofstream file(filename);
    if (!file.is_open()) return false;
    file << playerFloor << " " << playerRoom << " " << energy << " " << time << " " << score << "\n";
    file << emergencyTripsLeft << "\n";
    file << inventoryCount << "\n";
    for(int i=0; i<inventoryCount; i++) file << inventory[i] << " ";
    file << "\n";
   
    // objectives : Key- Passenger- Cat- Lift2

    for(int i=0; i<NUM_OBJECTIVES; i++) file << objectives[i] << " ";
    file << "\n";

    return true;
}

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;
    file >> playerFloor >> playerRoom >> energy >> time >> score;
    file >> emergencyTripsLeft;
    file >> inventoryCount;
    for(int i=0; i<inventoryCount; i++) file >> inventory[i];
    for(int i=0; i<NUM_OBJECTIVES; i++) { int v; file >> v; objectives[i] = v; }
    return true;
}

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory) {
    std::ofstream file(filename);
    if (!file.is_open()) return;
    file << "=== GAME SUMMARY ===\n";
    file << "Result: " << (victory ? "VICTORY" : "DEFEAT") << "\n";
    file << "Score: " << score << "\n";
    file << "Energy Left: " << remainingEnergy << "\n";
    file << "Time Left: " << remainingTime << "\n";
    file << "Train Key Obtained: " << (objectives[OBJ_TRAIN_KEY] ? "Yes" : "No") << "\n";
    file << "Passenger Rescued: " << (objectives[OBJ_PASSENGER_RESCUED] ? "Yes" : "No") << "\n";
    file << "Cat Secured: "        << (objectives[OBJ_CAT_SECURED]       ? "Yes" : "No") << "\n";
    file << "Lift 2 Active: "      << (objectives[OBJ_LIFT2_ACTIVE]      ? "Yes" : "No") << "\n";
}