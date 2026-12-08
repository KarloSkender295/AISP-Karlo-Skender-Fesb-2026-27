
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static int max = 0;
static int current = 0;

typedef struct Node* Position;

struct Node {
    int element;
    int priority;
    Position next;
};

Position create_node();
int push(Position, int);
int pop(Position);
int print_list(Position);
int enqueue(Position, int);
int dequeue(Position);
int deleteList(Position);

int main() {
    srand((unsigned int)time(NULL));

    char input = ' ';
    char action = ' ';
    int num = 0;

    Position pStack = create_node();
    Position pQueue = create_node();

    if (pStack == NULL || pQueue == NULL) {
        printf("ERROR: neuspjela alokacija memorije!\n");

        if (pStack != NULL) {
            free(pStack);
        }

        if (pQueue != NULL) {
            free(pQueue);
        }

        return 1;
    }

    do {
        printf("\nOdaberi:\n");
        printf("a) Cirkularni stack\n");
        printf("b) Queue s prioritetom\n");
        printf("x) Exit\n");

        scanf(" %c", &input);

        switch (input) {

        case 'a': {

            printf("Unesite maksimalan broj elemenata stoga: ");
            scanf("%d", &max);

            if (max < 0) {
                printf("ERROR, maksimalan broj ne moze biti negativan!\n");
                break;
            }

            do {
                printf("\nSTACK - Odaberi:\n");
                printf("a) Push\n");
                printf("b) Pop\n");
                printf("c) Ispis\n");
                printf("x) Exit\n");

                scanf(" %c", &action);

                if (action == 'a') {

                    num = rand() % (100 - 10 + 1) + 10;

                    if (push(pStack, num) != 0) {
                        printf("Push nije uspio!\n");
                    }
                }

                else if (action == 'b') {

                    if (pop(pStack) != 0) {
                        printf("Pop nije uspio!\n");
                    }
                }

                else if (action == 'c') {
                    print_list(pStack);
                }

            } while (action != 'x');

            break;
        }

        case 'b': {

            do {
                printf("\nQUEUE - Odaberi:\n");
                printf("a) Enqueue\n");
                printf("b) Dequeue\n");
                printf("c) Ispis\n");
                printf("x) Exit\n");

                scanf(" %c", &action);

                if (action == 'a') {

                    num = rand() % (100 - 10 + 1) + 10;

                    int status = enqueue(pQueue, num);

                    if (status < 0) {
                        printf("Enqueue nije uspio!\n");
                    }
                }

                else if (action == 'b') {

                    if (dequeue(pQueue) != 0) {
                        printf("Dequeue nije uspio!\n");
                    }
                }

                else if (action == 'c') {
                    print_list(pQueue);
                }

            } while (action != 'x');

            break;
        }

        }

    } while (input != 'x');

    deleteList(pStack);
    free(pStack);

    deleteList(pQueue);
    free(pQueue);

    return 0;
}

Position create_node() {

    Position node = (Position)malloc(sizeof(struct Node));

    if (node == NULL) {
        printf("ERROR, alokacija cvora\n");
        return NULL;
    }

    node->element = 0;
    node->priority = rand() % (5 - 1 + 1) + 1;
    node->next = NULL;

    return node;
}

int push(Position p, int number) {

    if (p == NULL) {
        printf("ERROR, push null pointer\n");
        return 1;
    }

    if (max > 0 && current >= max) {
        printf("Stog je pun! Maksimalan broj elemenata je %d\n", max);
        return 2;
    }

    Position node = create_node();

    if (node == NULL) {
        return 3;
    }

    node->element = number;

    if (p->next == NULL) {
        node->next = node;
        p->next = node;
    }
    else {
        Position last = p->next;

        while (last->next != p->next) {
            last = last->next;
        }

        node->next = p->next;
        p->next = node;
        last->next = node;
    }

    current++;

    printf("Dodano na stog: %d\n", number);

    return 0;
}

int pop(Position p) {

    if (p == NULL) {
        printf("ERROR, pop null pointer\n");
        return 1;
    }

    if (p->next == NULL) {
        printf("Stog je prazan!\n");
        return 2;
    }

    Position temp = p->next;

    if (temp->next == temp) {
        p->next = NULL;
    }
    else {
        Position last = temp;

        while (last->next != temp) {
            last = last->next;
        }

        p->next = temp->next;
        last->next = p->next;
    }

    printf("Uklonjeno sa stoga: %d\n", temp->element);

    free(temp);

    current--;

    return 0;
}

int print_list(Position p) {

    if (p == NULL) {
        printf("ERROR, print list null pointer\n");
        return 1;
    }

    Position currentNode = p->next;

    if (currentNode == NULL) {
        printf("Lista je prazna.\n");
        return 2;
    }

    do {
        printf("Element: %d\n", currentNode->element);
        currentNode = currentNode->next;

    } while (currentNode != p->next);

    return 0;
}

int enqueue(Position p, int number) {

    if (p == NULL) {
        printf("ERROR, enqueue null pointer\n");
        return -1;
    }

    Position node = create_node();

    if (node == NULL) {
        return -2;
    }

    node->element = number;

    Position currentNode = p;

    while (currentNode->next != NULL) {

        if (node->priority > currentNode->next->priority) {
            break;
        }

        currentNode = currentNode->next;
    }

    node->next = currentNode->next;
    currentNode->next = node;

    printf("Dodano: %d | Prioritet: %d\n",
        node->element, node->priority);

    return node->priority;
}

int dequeue(Position p) {

    if (p == NULL) {
        printf("ERROR, dequeue null pointer\n");
        return 1;
    }

    if (p->next == NULL) {
        printf("Red je prazan!\n");
        return 2;
    }

    Position temp = p->next;

    printf("Uklonjeno: %d | Prioritet: %d\n",
        temp->element, temp->priority);

    p->next = temp->next;

    free(temp);

    return 0;
}

int deleteList(Position p) {

    if (p == NULL) {
        printf("ERROR, delete list null pointer\n");
        return 1;
    }

    if (p == NULL) {
        return 1;
    }

    if (p->next != NULL) {

        Position currentNode = p->next;

        if (currentNode->next == currentNode) {
            free(currentNode);
            p->next = NULL;
            return 0;
        }

        Position start = currentNode;

        while (currentNode->next != start) {
            Position next = currentNode->next;
            currentNode->next = NULL;
            free(currentNode);
            currentNode = next;
        }

        free(currentNode);
        p->next = NULL;
    }

    return 0;
}
