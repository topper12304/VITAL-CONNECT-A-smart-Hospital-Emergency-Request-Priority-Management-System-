#include "data_structure.h"

// Global Definitions (इनकी परिभाषा सिर्फ यहीं है, अन्य .c फाइलों में नहीं)
struct Doctor *doctorTable[HASH_SIZE]; 
struct InventoryNode *inventoryRoot = NULL;

// Function to free all allocated patient memory
void free_all_memory(struct Patient *head) {
    struct Patient *current = head;
    struct Patient *next;

    while (current != NULL) {
        next = current->next;
        free(current); // Node ko free karna
        current = next;
    }
    printf("INFO: All allocated patient memory has been freed.\n");
}

// Function to free the Doctor Hash Table memory
void free_doctor_memory() {
    for (int i = 0; i < HASH_SIZE; i++) {
        struct Doctor *current = doctorTable[i];
        struct Doctor *next;
        while (current != NULL) {
            next = current->next;
            free(current);
            current = next;
        }
        doctorTable[i] = NULL;
    }
    printf("INFO: Doctor Hash Table memory freed.\n");
}

// Function to free the Inventory BST memory (Post-order Traversal)
void free_inventory_memory(struct InventoryNode *root) {
    if (root != NULL) {
        free_inventory_memory(root->left);
        free_inventory_memory(root->right);
        free(root);
    }
}


// --- 4. MAIN MENU AND CONTROL FLOW ---

void display_menu() {
    printf("\n\n===== HOSPITAL EMERGENCY MANAGEMENT SYSTEM (C) =====\n");
    printf("--- Patient & Room Management (Linked List & Array) ---\n");
    printf("1. Add New Patient \n");
    printf("2. Display Patients \n");
    printf("3. Update Patient Details\n");
    printf("4. Discharge Patient\n");
    printf("5. Manually Free a Room\n");
    printf("6. Show Available Rooms\n");
    printf("--- Advanced Modules (Hash Table & BST) ---\n");
    printf("7. Add New Doctor\n");
    printf("8. Search Doctor by ID\n");
    printf("9. Display All Doctors\n");
    printf("10. Add/Update Inventory Item\n");
    printf("11. Search Inventory Item\n");
    printf("12. Display Full Inventory\n");
    printf("13. Exit System (Saves Data)\n");
    printf("==================================================\n");
    printf("Enter your choice: ");
}

int main() {
    // --- Data Structure Initializations ---
    struct Patient* head = NULL;
    struct Room rooms[MAX_ROOMS];
    
    // Room array ko initialize karna
    initializeRooms(rooms, MAX_ROOMS);
    
    // Doctor Hash Table ko initialize karna
    initDoctorTable();

    // Data persistence: Patient records load karna (FILE HANDLING)
    head = loadPatientRecords();
    
    // Local input variables
    int choice, age, severity, roomNo, subChoice, doctorId, itemId, quantity;
    char name[50], gender[10], disease[50], contact[15], searchName[50], spec[MAX_SPEC];

    do {
        int input_valid = 0;
        do {
            display_menu();
            if (scanf("%d", &choice) == 1) {
                input_valid = 1;
            } else {
                printf("\nERROR: Invalid input. Please enter a number between 1 and 13.\n");
                while(getchar() != '\n'); // Clear buffer
            }
        } while (input_valid == 0);

        getchar(); // Read trailing newline after scanf

        switch (choice) {
            case 1: // Add Patient
                printf("Enter Name: "); 
                fgets(name, 50, stdin); 
                name[strcspn(name, "\n")] = 0;

                printf("Enter Age: "); 
                scanf("%d", &age); 
                printf("Enter Gender: "); 
                getchar(); // Consume newline after scanf
                fgets(gender, 10, stdin); 
                gender[strcspn(gender, "\n")] = 0;

                printf("Enter Disease: "); 
                fgets(disease, 50, stdin); 
                disease[strcspn(disease, "\n")] = 0;

                printf("Enter Contact: ");
                fgets(contact, 15, stdin); 
                contact[strcspn(contact, "\n")] = 0;

                printf("Enter Severity (1-10): ");
                scanf("%d", &severity);
                getchar(); // Consume newline after scanf

                // Patient ko sorted list (Priority Queue) mein insert karna
                insertPatient(&head, name, age, gender, disease, contact, severity);
                printf("SUCCESS: Patient %s added to Emergency Queue.\n", name);

                // Room Assign karna
                assignRoomToPatient(head, rooms, MAX_ROOMS);
                break;

            case 2: // Display Patients
                printf("1. Display All Patients (Queue Order)\n");
                printf("2. Display Single Patient Details\n");
                printf("Enter your choice: ");
                scanf("%d", &subChoice);
                getchar();

                if (subChoice == 1){
                    displayPatients(head);
                } else if (subChoice == 2) {
                    printf("Enter patient name to search: ");
                    fgets(searchName, 50, stdin);
                    searchName[strcspn(searchName, "\n")] = 0;
                    displaySinglePatient(head, searchName);
                } else
                    printf("Invalid choice!\n");
                break;

            case 3: // Update Patient
                printf("Enter patient name to update: ");
                fgets(searchName, 50, stdin);
                searchName[strcspn(searchName, "\n")] = 0;
                updatePatient(&head, searchName, rooms, MAX_ROOMS);
                break;

            case 4: // Discharge Patient
                printf("Enter patient name to discharge: ");
                fgets(searchName, 50, stdin);
                searchName[strcspn(searchName, "\n")] = 0;
                dischargePatient(&head, rooms, MAX_ROOMS, searchName);
                break;

            case 5: // Free a Room Manually
                printf("Enter room number to free: ");
                scanf("%d", &roomNo);
                freeRoom(head, rooms, MAX_ROOMS, roomNo);
                break;

            case 6: // Show Available Rooms
                printf(" Total available rooms: %d\n", countFreeRooms(rooms, MAX_ROOMS));
                break;
            
            // --- DOCTOR MANAGEMENT (HASH TABLE) ---
            case 7: // Add Doctor
                printf("Enter Doctor ID: ");
                scanf("%d", &doctorId);
                getchar(); 
                printf("Enter Name: ");
                fgets(name, 50, stdin);
                name[strcspn(name, "\n")] = 0;
                printf("Enter Specialization: ");
                fgets(spec, MAX_SPEC, stdin);
                spec[strcspn(spec, "\n")] = 0;
                addDoctor(doctorId, name, spec);
                break;

            case 8: // Search Doctor
                printf("Enter Doctor ID to search: ");
                scanf("%d", &doctorId);
                break;

            case 9: // Display All Doctors
                displayAllDoctors();
                break;
            
            // --- INVENTORY MANAGEMENT (BST) ---
            case 10: // Add/Update Inventory Item
                printf("Enter Item ID: ");
                scanf("%d", &itemId);
                getchar();
                printf("Enter Item Name: ");
                fgets(name, 50, stdin);
                name[strcspn(name, "\n")] = 0;
                printf("Enter Quantity to Add: ");
                scanf("%d", &quantity);
                getchar();
                insertItem(itemId, name, quantity);
                break;
            
            case 11: // Search Inventory Item
                printf("Enter Item ID to search: ");
                scanf("%d", &itemId);
                searchItemByID(itemId);
                break;

            case 12: // Display Full Inventory
                printf("\n==== FULL INVENTORY (Sorted by Item ID) ====\n");
                printf("| %-8s | %-20s | %-8s |\n", "Item ID", "Name", "Quantity");
        
                displayInventory(inventoryRoot);
                printf("===========================================\n");
                break;


            case 13: // Exit System
                printf("\nExiting system... Saving data...\n");
                // --- Data Persistence (File I/O) ---
                savePatientRecords(head); // FILE HANDLING CALL
                
                // --- Memory Clean-up ---
                free_all_memory(head); // Patient Linked List
                free_doctor_memory(); // Doctor Hash Table
                free_inventory_memory(inventoryRoot); // Inventory BST
                
                return 0;

            default:
                printf("\nInvalid choice. Please enter a number between 1 and 13.\n");
        }
    } while (1); // Loop chalta rahega jab tak 13 na dabaya jaye
}

/*
PS C:\DS_PBL\Module\Hospital_Emergency_Management_system> gcc main.c Patient_Management.c Room_Management.c Doctor_Management.c Inventory.c -o hms*/