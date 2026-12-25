#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

static void freeList(struct Node *head) {
    while (head != NULL) {
        struct Node *next = head->next;
        free(head);
        head = next;
    }
}

static void display(const struct Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    printf("Linked List elements: ");
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main(void) {
    struct Node *head = NULL;
    struct Node *tail = NULL;
    int n;

    printf("Enter number of nodes: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Please enter a non-negative number of nodes.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; i++) {
        struct Node *newNode = malloc(sizeof *newNode);
        if (newNode == NULL) {
            fprintf(stderr, "Memory allocation failed.\n");
            freeList(head);
            return EXIT_FAILURE;
        }

        printf("Enter data for node %d: ", i + 1);
        if (scanf("%d", &newNode->data) != 1) {
            fprintf(stderr, "Please enter an integer.\n");
            free(newNode);
            freeList(head);
            return EXIT_FAILURE;
        }
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;
    }

    display(head);
    freeList(head);
    return EXIT_SUCCESS;
}
