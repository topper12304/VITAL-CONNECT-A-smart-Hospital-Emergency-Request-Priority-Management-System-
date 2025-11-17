#include "data_structure.h"

// Room array ko initialize karna
void initializeRooms(struct Room rooms[], int totalRooms) {
    for (int i = 0; i < totalRooms; i++) {
        rooms[i].roomNo = i + 1;
        rooms[i].isOccupied = 0; // Sab rooms free hain
    }
    printf("\nINFO: %d rooms initialized successfully.\n", totalRooms);
}

// Free rooms count karna
int countFreeRooms(struct Room rooms[], int totalRooms) {
    int freeCount = 0;
    for (int i = 0; i < totalRooms; i++)
        if (rooms[i].isOccupied == 0)
            freeCount++;
    return freeCount;
}

// Patient ko room assign karna (first available room)
void assignRoomToPatient(struct Patient* patient, struct Room rooms[], int totalRooms) {
    int roomAssigned = 0;
    // Sequential search for the first free room
    for (int i = 0; i < totalRooms; i++) {
        if (rooms[i].isOccupied == 0) {
            rooms[i].isOccupied = 1;
            patient->roomNo = rooms[i].roomNo;
            printf(" Room %d automatically assigned to %s.\n", rooms[i].roomNo, patient->name);
            roomAssigned = 1;
            break;
        }
    }

    if (!roomAssigned)
        printf(" No rooms available right now for %s. Patient remains in the Emergency Queue.\n", patient->name);

    printf(" Rooms available now: %d\n", countFreeRooms(rooms, totalRooms));
}

// Room ko free karna (patient discharge ke baad manually bhi)
void freeRoom(struct Patient* head, struct Room rooms[], int totalRooms, int roomToFree) {
    struct Patient* temp = head;
    int found = 0;
    int roomIndex = -1;

    // 1. Check if the room number is valid
    if (roomToFree < 1 || roomToFree > totalRooms) {
        printf("\nERROR: Invalid room number (%d).\n", roomToFree);
        return;
    }

    // Room ka index find karna
    roomIndex = roomToFree - 1;

    // 2. Room ko patient se dissociate karna
    while (temp != NULL) {
        if (temp->roomNo == roomToFree) {
            printf("\nRoom %d freed from patient %s.\n", roomToFree, temp->name);
            temp->roomNo = -1; // Patient ko queue mein wapas bhej diya
            found = 1;
            break;
        }
        temp = temp->next;
    }

    // 3. Room ki state update karna
    if (rooms[roomIndex].isOccupied == 1) {
        rooms[roomIndex].isOccupied = 0;
        printf("SUCCESS: Room %d is now free.\n", roomToFree);
    } else {
        printf("WARNING: Room %d was already free.\n", roomToFree);
    }
    
    printf(" Rooms available now: %d\n", countFreeRooms(rooms, totalRooms));
}