#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This represents one item in our list
struct Node {
    char* data;
    struct Node* prev;
    struct Node* next;
};

// This helps us verify we created a node correctly
struct Node* createNode(char* data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = strdup(data); // Allocate memory for the string
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Inserts a new item at the start of the list
void insert(struct Node** head, char* data) {
    struct Node* newNode = createNode(data);
    newNode->next = *head;
    if (*head != NULL) {
        (*head)->prev = newNode;
    }
    *head = newNode;
}

// Finds an item in the list
struct Node* find(struct Node* head, char* data) {
    struct Node* current = head;
    while (current != NULL) {
        if (strcmp(current->data, data) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Deletes a specific item
void deleteNode(struct Node** head, struct Node* del) {
    if (*head == NULL || del == NULL) return;

    if (*head == del) {
        *head = del->next;
    }

    if (del->next != NULL) {
        del->next->prev = del->prev;
    }

    if (del->prev != NULL) {
        del->prev->next = del->next;
    }

    free(del->data);
    free(del);
}

int main() {
    struct Node* head = NULL;

    // Testing the list
    insert(&head, "Task 1");
    insert(&head, "Task 2");
    insert(&head, "Task 3");

    printf("Added 3 tasks.\n");

    struct Node* found = find(head, "Task 2");
    if (found != NULL) {
        printf("Found: %s\n", found->data);
        deleteNode(&head, found);
        printf("Deleted Task 2.\n");
    }

    return 0;
}