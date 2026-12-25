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

static int deleteNode(struct Node **head, int key) {
    struct Node *current = *head;
    struct Node *previous = NULL;

    while (current != NULL && current->data != key) {
        previous = current;
        current = current->next;
    }
    if (current == NULL) {
        return 0;
    }

    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }
    free(current);
    return 1;
}

int main(void) {
    struct Node *head = NULL;
    int n;
    int value;
    int key;

    printf("Enter number of nodes: ");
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

    printf("Enter value to delete: ");
    if (scanf("%d", &key) != 1) {
        fprintf(stderr, "Please enter an integer.\n");
        freeList(head);
        return EXIT_FAILURE;
    }

    if (deleteNode(&head, key)) {
        printf("Node with value %d deleted.\n", key);
    } else {
        printf("Value %d not found.\n", key);
    }

    printf("After deletion: ");
    display(head);
    freeList(head);
    return EXIT_SUCCESS;
}
