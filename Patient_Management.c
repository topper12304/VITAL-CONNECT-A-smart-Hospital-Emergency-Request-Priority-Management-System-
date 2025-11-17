#include "data_structure.h"

// --- PATIENT LINKED LIST FUNCTIONS ---

// Patient Node Create karna
struct Patient* createPatient(char name[], int age, char gender[], char disease[], char contact[], int severity) {
    struct Patient* newPatient = (struct Patient*)malloc(sizeof(struct Patient));
    if (newPatient == NULL) {
        printf("ERROR: Memory allocation failed for new patient.\n");
        return NULL;
    }
    strcpy(newPatient->name, name);
    newPatient->age = age;
    strcpy(newPatient->gender, gender);
    strcpy(newPatient->disease, disease);
    strcpy(newPatient->contact, contact);
    newPatient->severity = severity;
    newPatient->roomNo = -1;
    newPatient->next = NULL;
    return newPatient;
}

// Patient ko severity ke hisab se sorted order mein insert karna (Priority Queue)
void insertPatient(struct Patient** head, char name[], int age, char gender[], char disease[], char contact[], int severity) {
    struct Patient* newPatient = createPatient(name, age, gender, disease, contact, severity);
    if (newPatient == NULL) return;
    
    // CASE 1: Insertion at Head (list empty ya naya patient highest severity wala ho)
    if (*head == NULL || (*head)->severity < severity) {
        newPatient->next = *head;
        *head = newPatient;
    } else {
        // CASE 2: Insertion in the middle or end
        struct Patient* temp = *head;
        while (temp->next != NULL && temp->next->severity >= severity)
            temp = temp->next;
        newPatient->next = temp->next;
        temp->next = newPatient;
    }
}

// Patient details update karna aur agar severity badle to list mein re-insert karna
void updatePatient(struct Patient** head, char name[], struct Room rooms[], int totalRooms) {
    struct Patient* temp = *head;
    while (temp != NULL) {
        if (strcasecmp(temp->name, name) == 0) {
            printf("\nUpdating details for %s:\n", temp->name);
            printf("Enter new Age: ");
            scanf("%d", &temp->age);
            getchar();
            printf("Enter new Gender: ");
            fgets(temp->gender, 10, stdin);
            temp->gender[strcspn(temp->gender, "\n")] = 0;
            printf("Enter new Disease: ");
            fgets(temp->disease, 50, stdin);
            temp->disease[strcspn(temp->disease, "\n")] = 0;
            printf("Enter new Contact: ");
            fgets(temp->contact, 15, stdin);
            temp->contact[strcspn(temp->contact, "\n")] = 0;
            
            int oldSeverity = temp->severity;
            printf("Enter new Severity (1-10): ");
            scanf("%d", &temp->severity);

            // Agar severity change hui hai to list ko adjust karna
            if (oldSeverity != temp->severity) {
                // Patient ko list se temporary hatana
                struct Patient* patientToReinsert = temp;
                struct Patient* prev = NULL;

                if (*head == temp)
                    *head = temp->next;
                else {
                    prev = *head;
                    while (prev != NULL && prev->next != temp)
                        prev = prev->next;
                    if (prev != NULL)
                        prev->next = temp->next;
                }

                patientToReinsert->next = NULL;
                // Patient ko naye severity ke hisab se dobara insert karna
                insertPatient(head, patientToReinsert->name, patientToReinsert->age,
                              patientToReinsert->gender, patientToReinsert->disease,
                              patientToReinsert->contact, patientToReinsert->severity);
            }
            
            printf("\nPatient details updated successfully!\n");
            return;
        }
        temp = temp->next;
    }
    printf("\nNo patient found with name '%s'.\n", name);
}

// Patient ko discharge karna (Linked List Deletion + Room Freeing)
void dischargePatient(struct Patient** head, struct Room rooms[], int totalRooms, char name[]) {
    struct Patient *temp = *head, *prev = NULL;

    while (temp != NULL) {
        if (strcasecmp(temp->name, name) == 0) {
            // Room ko free karna
            if (temp->roomNo != -1) {
                for (int i = 0; i < totalRooms; i++) {
                    if (rooms[i].roomNo == temp->roomNo)
                        rooms[i].isOccupied = 0;
                }
                printf("\nRoom %d freed.\n", temp->roomNo);
            }

            // Linked List se node hatana
            if (prev == NULL)
                *head = temp->next; // Head deletion
            else
                prev->next = temp->next; // Middle or End deletion

            printf("Patient %s discharged successfully.\n", temp->name);
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("\nNo patient found with name '%s'.\n", name);
}

// Saare patients ko display karna
void displayPatients(struct Patient* head) {
    if (head == NULL) {
        printf("\n--- No Patients in the Queue ---\n");
        return;
    }

    printf("\n==== Hospital Emergency Queue (Sorted by Severity) ====\n");
    printf("%-15s %-4s %-8s %-15s %-12s %-9s %-6s\n", "Name", "Age", "Gender", "Disease", "Contact", "Severity", "Room");
    printf("--------------------------------------------------------------------------------\n");
    
    while (head != NULL) {
        if (head->roomNo == -1)
            printf("%-15s %-4d %-8s %-15s %-12s %-9d %-6s\n",
                    head->name, head->age, head->gender, head->disease, head->contact, head->severity, "Queue");
        else
            printf("%-15s %-4d %-8s %-15s %-12s %-9d %-6d\n",
                    head->name, head->age, head->gender, head->disease, head->contact, head->severity, head->roomNo);
        head = head->next;
    }
    printf("================================================================================\n");
}

// Single patient ko name se display karna
void displaySinglePatient(struct Patient* head, char name[]) {
    struct Patient* temp = head;
    while (temp != NULL) {
        if (strcasecmp(temp->name, name) == 0) {
            printf("\n===== Patient Details =====\n");
            printf("Name       : %s\n", temp->name);
            printf("Age        : %d\n", temp->age);
            printf("Gender     : %s\n", temp->gender);
            printf("Disease    : %s\n", temp->disease);
            printf("Contact    : %s\n", temp->contact);
            printf("Severity   : %d\n", temp->severity);
            if (temp->roomNo == -1)
                printf("Room No.   : Not Allocated (In Queue)\n");
            else
                printf("Room No.   : %d\n", temp->roomNo);
            printf("===========================\n");
            return;
        }
        temp = temp->next;
    }
    printf("\n No patient found with name '%s'.\n", name);
}

// --- FILE I/O AND PERSISTENCE (FILE HANDLING) ---

// Patient records ko binary file mein save karna
void savePatientRecords(struct Patient *head) {
    FILE *fp = fopen("patients.dat", "wb");
    if (fp == NULL) {
        printf("\nERROR: Could not open patients.dat for saving.\n");
        return;
    }

    struct Patient *current = head;
    while (current != NULL) {
        // Sirf data members ko file mein likhna
        fwrite(current, sizeof(struct Patient) - sizeof(struct Patient*), 1, fp);
        current = current->next;
    }

    fclose(fp);
    printf("INFO: All patient records saved to patients.dat.\n");
}

// Patient records ko binary file se load karna
struct Patient* loadPatientRecords() {
    FILE *fp = fopen("patients.dat", "rb");
    if (fp == NULL) {
        printf("INFO: patients.dat not found. Starting with an empty queue.\n");
        return NULL;
    }

    struct Patient *head = NULL;
    struct Patient tempPatient;
    
    // File se data read karna
    while (fread(&tempPatient, sizeof(struct Patient) - sizeof(struct Patient*), 1, fp) == 1) {
        // Read kiye gaye data se naya node banana (Memory allocation)
        struct Patient *newPatient = createPatient(
            tempPatient.name, tempPatient.age, tempPatient.gender, 
            tempPatient.disease, tempPatient.contact, tempPatient.severity
        );

        // Priority Queue mein naye sire se insert karna (Taaki linked list pointers sahi ban jaayen)
        if (newPatient != NULL) {
            // Hum insertPatient use nahi kar sakte kyunki roomNo -1 ho jaayega
            // Isliye hum manually sorted insert karte hain
            newPatient->roomNo = tempPatient.roomNo; // Room no. ko maintain karna
            
            // Reinsert logic as Priority Queue
            if (head == NULL || head->severity < newPatient->severity) {
                newPatient->next = head;
                head = newPatient;
            } else {
                struct Patient *current = head;
                while (current->next != NULL && current->next->severity >= newPatient->severity)
                    current = current->next;
                newPatient->next = current->next;
                current->next = newPatient;
            }
        }
    }

    fclose(fp);
    printf("INFO: Patient records loaded from patients.dat.\n");
    return head;
}