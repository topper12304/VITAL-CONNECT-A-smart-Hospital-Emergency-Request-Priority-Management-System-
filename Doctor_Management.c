#include "data_structure.h"

// Note: struct Doctor *doctorTable[HASH_SIZE]; line ko hata diya gaya hai.

// Hash function: ID ko hash index mein badalna
int hashFunction(int id) {
    return id % HASH_SIZE;
}

// Doctor Table ko NULL se initialize karna
void initDoctorTable() {
    for (int i = 0; i < HASH_SIZE; i++) {
        doctorTable[i] = NULL;
    }
    printf("INFO: Doctor Hash Table initialized.\n");
}

// Doctor record add karna (Insertion with collision handling via Linked List)
void addDoctor(int id, char name[], char spec[]) {
    int index = hashFunction(id);
    
    // Check for duplicate ID
    struct Doctor *temp = doctorTable[index];
    while(temp != NULL) {
        if (temp->doctor_id == id) {
            printf("\nERROR: Doctor ID %d already exists.\n", id);
            return;
        }
        temp = temp->next;
    }

    // Naya Doctor node banana
    struct Doctor *newDoctor = (struct Doctor*)malloc(sizeof(struct Doctor));
    if (newDoctor == NULL) {
        printf("\nERROR: Memory allocation failed for new doctor.\n");
        return;
    }
    newDoctor->doctor_id = id;
    strcpy(newDoctor->name, name);
    strcpy(newDoctor->specialization, spec);

    // Hash index par Linked List ke beginning mein insert karna
    newDoctor->next = doctorTable[index];
    doctorTable[index] = newDoctor;
    
    printf("\nSUCCESS: Doctor %s (ID: %d) added to hash table.\n", name, id);
}

// Doctor ko ID se search karna
void searchDoctorByID(int id) {
    int index = hashFunction(id);
    struct Doctor *current = doctorTable[index];
    
    printf("\n--- Searching Doctor ID %d ---\n", id);

    while (current != NULL) {
        if (current->doctor_id == id) {
            printf("--- DOCTOR FOUND (Index: %d) ---\n", index);
            printf("ID: %d\n", current->doctor_id);
            printf("Name: %s\n", current->name);
            printf("Specialization: %s\n", current->specialization);
            printf("-------------------------------\n");
            return;
        }
        current = current->next;
    }

    printf("ERROR: Doctor ID %d not found.\n", id);
}

// Saare doctors ko display karna (Hash Table traversal)
void displayAllDoctors() {
    printf("\n==== ALL DOCTOR RECORDS (Hash Table Traversal) ====\n");
    for (int i = 0; i < HASH_SIZE; i++) {
        struct Doctor *current = doctorTable[i];
        if (current != NULL) {
            printf("Bucket %d:\n", i);
            while (current != NULL) {
                printf("  -> ID: %d, Name: %s, Specialization: %s\n", 
                        current->doctor_id, current->name, current->specialization);
                current = current->next;
            }
        }
    }
    printf("===================================================\n");
}