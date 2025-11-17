#include "data_structure.h"

// Note: struct InventoryNode *inventoryRoot = NULL; line ko hata diya gaya hai.

// New Item Node create karna
struct InventoryNode *createItemNode(int id, char name[], int qty) {
    struct InventoryNode *newNode = (struct InventoryNode*)malloc(sizeof(struct InventoryNode));
    if (newNode == NULL) {
        printf("ERROR: Memory allocation failed for new item.\n");
        return NULL;
    }
    newNode->item_id = id;
    strcpy(newNode->name, name);
    newNode->quantity = qty;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Item ko BST mein insert karna
void insertItem(int id, char name[], int qty) {
    struct InventoryNode *newNode = createItemNode(id, name, qty);
    if (newNode == NULL) return;

    if (inventoryRoot == NULL) {
        inventoryRoot = newNode;
        printf("SUCCESS: Item %s (ID: %d) added to inventory.\n", name, id);
        return;
    }

    struct InventoryNode *current = inventoryRoot;
    struct InventoryNode *parent = NULL;

    while (current != NULL) {
        parent = current;
        if (id < current->item_id) {
            current = current->left;
        } else if (id > current->item_id) {
            current = current->right;
        } else {
            // Duplicate ID handling (Stock update)
            current->quantity += qty;
            printf("INFO: Item ID %d already exists. Stock updated to %d.\n", id, current->quantity);
            free(newNode); // Naya node free karo
            return;
        }
    }

    if (id < parent->item_id) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    
    printf("SUCCESS: Item %s (ID: %d) added to inventory.\n", name, id);
}

// Inventory ko Item ID ke ascending order mein display karna (Inorder Traversal)
void displayInventory(struct InventoryNode *root) {
    if (root != NULL) {
        displayInventory(root->left); // Left Subtree
        printf("| %-8d | %-20s | %-8d |\n", root->item_id, root->name, root->quantity);
        displayInventory(root->right); // Right Subtree
    }
}

// Item ko ID se search karna
void searchItemByID(int id) {
    struct InventoryNode *current = inventoryRoot;
    
    while (current != NULL) {
        if (id == current->item_id) {
            printf("\n--- ITEM FOUND ---\n");
            printf("ID: %d\n", current->item_id);
            printf("Name: %s\n", current->name);
            printf("Quantity: %d\n", current->quantity);
            printf("------------------\n");
            return;
        } else if (id < current->item_id) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    printf("\nERROR: Item ID %d not found in inventory.\n", id);
}