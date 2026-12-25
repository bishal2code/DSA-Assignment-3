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

static int insertAtPosition(struct Node **head, int value, int position) {
    if (position < 1) {
        return 0;
    }

    struct Node *newNode = malloc(sizeof *newNode);
    if (newNode == NULL) {
        return -1;
    }
    newNode->data = value;

    if (position == 1) {
        newNode->next = *head;
        *head = newNode;
        return 1;
    }

    struct Node *current = *head;
    for (int i = 1; i < position - 1 && current != NULL; i++) {
        current = current->next;
    }
    if (current == NULL) {
        free(newNode);
        return 0;
    }

    newNode->next = current->next;
    current->next = newNode;
    return 1;
}

static int append(struct Node **head, int value) {
    struct Node *newNode = malloc(sizeof *newNode);
    if (newNode == NULL) {
        return 0;
    }
    newNode->data = value;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
        return 1;
    }

    struct Node *tail = *head;
    while (tail->next != NULL) {
        tail = tail->next;
    }
    tail->next = newNode;
    return 1;
}

int main(void) {
    struct Node *head = NULL;
    int n;
    int value;
    int position;

    printf("Enter number of initial nodes: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Please enter a non-negative number of nodes.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter data: ");
        if (scanf("%d", &value) != 1 || !append(&head, value)) {
            fprintf(stderr, "Invalid input or memory allocation failed.\n");
            freeList(head);
            return EXIT_FAILURE;
        }
    }

    printf("Initial: ");
    display(head);

    printf("Enter position to insert (starting at 1): ");
    if (scanf("%d", &position) != 1) {
        fprintf(stderr, "Please enter an integer position.\n");
        freeList(head);
        return EXIT_FAILURE;
    }
    printf("Enter value to insert: ");
    if (scanf("%d", &value) != 1) {
        fprintf(stderr, "Please enter an integer value.\n");
        freeList(head);
        return EXIT_FAILURE;
    }

    int result = insertAtPosition(&head, value, position);
    if (result == 0) {
        fprintf(stderr, "Position out of range.\n");
        freeList(head);
        return EXIT_FAILURE;
    }
    if (result < 0) {
        fprintf(stderr, "Memory allocation failed.\n");
        freeList(head);
        return EXIT_FAILURE;
    }

    printf("After insertion: ");
    display(head);
    freeList(head);
    return EXIT_SUCCESS;
}
