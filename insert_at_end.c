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

    printf("Linked List: ");
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

static struct Node *insertAtEnd(struct Node *head, int value) {
    struct Node *newNode = malloc(sizeof *newNode);
    if (newNode == NULL) {
        return NULL;
    }

    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        return newNode;
    }

    struct Node *tail = head;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = newNode;
    return head;
}

int main(void) {
    struct Node *head = NULL;
    int n;
    int value;

    printf("Enter number of initial nodes: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Please enter a non-negative number of nodes.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter data: ");
        if (scanf("%d", &value) != 1) {
            fprintf(stderr, "Please enter an integer.\n");
            freeList(head);
            return EXIT_FAILURE;
        }

        struct Node *newHead = insertAtEnd(head, value);
        if (newHead == NULL) {
            fprintf(stderr, "Memory allocation failed.\n");
            freeList(head);
            return EXIT_FAILURE;
        }
        head = newHead;
    }

    printf("Initial: ");
    display(head);

    printf("Enter value to insert at end: ");
    if (scanf("%d", &value) != 1) {
        fprintf(stderr, "Please enter an integer.\n");
        freeList(head);
        return EXIT_FAILURE;
    }

    struct Node *newHead = insertAtEnd(head, value);
    if (newHead == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        freeList(head);
        return EXIT_FAILURE;
    }
    head = newHead;

    printf("After insertion at end: ");
    display(head);
    freeList(head);
    return EXIT_SUCCESS;
}
