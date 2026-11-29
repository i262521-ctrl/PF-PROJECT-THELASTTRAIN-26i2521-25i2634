#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
#include <iomanip>

void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft) {
    std::cout << "\n--------------------------------------------------\n";
    std::cout << "Location: F" << playerFloor << "-R" << playerRoom 
              << " | Energy: " << energy << " | Time: " << time 
              << " | Score: " << score << "\n";
    std::cout << "Inventory: ";
    if (inventoryCount == 0) std::cout << "(Empty)";
    for (int i = 0; i < inventoryCount; i++) {
        std::cout << "[" << getEntityName(inventory[i]) << "] ";
    }
    std::cout << "| Emergency Trips Left: " << emergencyTripsLeft << "\n";
    std::cout << "--------------------------------------------------\n";
}

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount) {
    std::cout << "Items in this room: ";
    if (entityCount == 0) std::cout << "None";
    for (int i = 0; i < entityCount; i++) {
        std::cout << "[" << getEntityName(roomEntities[floor-1][room-1][i]) << "] ";
    }
    std::cout << "\n";
}

void renderAsciiBuilding(int playerFloor, int playerRoom) {
     
    std::cout << "\n[Building Map - Floors 5 to 1]\n";
    for (int f = NUM_FLOORS; f >= 1; f--) {
        std::cout << "Floor " << f << ": ";
        for (int r = 1; r <= ROOMS_PER_FLOOR; r++) {
            if (f == playerFloor && r == playerRoom) std::cout << "[ 🥷 ] ";
            else std::cout << "[     ] ";
        }
        std::cout << "\n";
    }
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]) {
    std::cout << "\n--- Objectives ---\n";
    std::cout << (objectives[OBJ_TRAIN_KEY] ? "[✔]" : "[X]") << " Found Train Key\n";
    std::cout << (objectives[OBJ_PASSENGER_RESCUED] ? "[✔]" : "[X]") << " Rescued Passenger\n";
    std::cout << (objectives[OBJ_CAT_SECURED] ? "[✔]" : "[X]") << " Secured Cat\n";
    std::cout << (objectives[OBJ_LIFT2_ACTIVE] ? "[✔]" : "[X]") << " Lift 2 Active\n";
}
