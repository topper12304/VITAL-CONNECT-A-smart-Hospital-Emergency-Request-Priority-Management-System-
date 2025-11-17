#ifndef DATA_STRUCTURE_H
#define DATA_STRUCTURE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // Hashing aur input ke liye

// Global Constants
#define MAX_ROOMS 50
#define HASH_SIZE 31 // Hash Table ka size (Prime number fast searching ke liye)
#define MAX_SPEC 30 // Max length for Doctor Specialization

// --- 1. DATA STRUCTURE DEFINITIONS ---

// Patient Data Structure (Linked List Node for Priority Queue)
struct Patient {
    char name[50];
    int age;
    char gender[10];
    char disease[50];
    char contact[15];
    int severity; // Used for Priority Queue (Higher number means higher priority/severity)
    int roomNo;
    struct Patient* next;
};

// Room Management Structure (Array based)
struct Room {
    int roomNo;
    int isOccupied; // 0=Free, 1=Occupied
};

// Doctor Data Structure (Linked List Node for Hash Table)
struct Doctor {
    int doctor_id;
    char name[50];
    char specialization[MAX_SPEC];
    struct Doctor *next; // Hash Table collision ke liye linked list
};

// Inventory Data Structure (Node for Binary Search Tree - BST)
struct InventoryNode {
    int item_id;
    char name[50];
    int quantity;
    struct InventoryNode *left, *right;
};

// Global Array of Linked Lists for Doctor Hash Table
extern struct Doctor *doctorTable[HASH_SIZE];

// Global Root for Inventory BST
extern struct InventoryNode *inventoryRoot;


// --- 2. PATIENT MANAGEMENT PROTOTYPES (patient.c) ---

struct Patient* createPatient(char name[], int age, char gender[], char disease[], char contact[], int severity);
void insertPatient(struct Patient** head, char name[], int age, char gender[], char disease[], char contact[], int severity);
void updatePatient(struct Patient** head, char name[], struct Room rooms[], int totalRooms);
void dischargePatient(struct Patient** head, struct Room rooms[], int totalRooms, char name[]);
void displayPatients(struct Patient* head);
void displaySinglePatient(struct Patient* head, char name[]);
// Persistence Prototypes
void savePatientRecords(struct Patient *head);
struct Patient* loadPatientRecords();


// --- 3. ROOM MANAGEMENT PROTOTYPES (room.c) ---

void initializeRooms(struct Room rooms[], int totalRooms);
int countFreeRooms(struct Room rooms[], int totalRooms);
void assignRoomToPatient(struct Patient* patient, struct Room rooms[], int totalRooms);
void freeRoom(struct Patient* head, struct Room rooms[], int totalRooms, int roomToFree);


// --- 4. DOCTOR MANAGEMENT PROTOTYPES (doctor.c) ---
void initDoctorTable();
void addDoctor(int id, char name[], char spec[]);
void searchDoctorByID(int id);
void displayAllDoctors();

// --- 5. INVENTORY MANAGEMENT PROTOTYPES (inventory.c) ---
void insertItem(int id, char name[], int qty);
void displayInventory(struct InventoryNode *root);
void searchItemByID(int id);


#endif // DATA_STRUCTURE_H