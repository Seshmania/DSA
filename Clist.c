// Contiguous List Implementation in C
#include <stdio.h>
#include <stdlib.h>

#define MAXLIST 100

struct CList {
    int items[MAXLIST];
    int last_index;
};

void insert(struct CList *list, int x) {
    if (list->last_index == MAXLIST - 1) {
        printf("\nList is Full\n");
        return;
    }

    int n = list->last_index + 1;   // current item count
    int pos;                        // 1-based position from user

    if (n == 0) {
        // Empty list: no need to ask; only position 1 makes sense
        pos = 1;
        printf("Inserting at position 1 (list was empty)\n");
    } else {
        printf("Enter position to insert (1..%d, %d = append): ", n, n + 1);
        if (scanf("%d", &pos) != 1) { printf("Invalid input\n"); return; }
        if (pos < 1 || pos > n + 1) { printf("Invalid position\n"); return; }
    }

    int idx = pos - 1; // convert to 0-based
    for (int i = list->last_index; i >= idx; --i)
        list->items[i + 1] = list->items[i];

    list->items[idx] = x;
    list->last_index++;
    printf("%d inserted at position %d\n", x, pos);
}

int removeItem(struct CList *list) {
    if (list->last_index == -1) {
        printf("\nList is empty.\n");
        return -1;
    }
    int n = list->last_index + 1;
    int pos;
    printf("Enter position to delete (1..%d): ", n);
    if (scanf("%d", &pos) != 1) { printf("Invalid input\n"); return -1; }
    if (pos < 1 || pos > n) { printf("Invalid position\n"); return -1; }

    int idx = pos - 1;
    int x = list->items[idx];
    for (int i = idx; i < list->last_index; ++i)
        list->items[i] = list->items[i + 1];

    list->last_index--;
    printf("Removed: %d (from position %d)\n", x, pos);
    return x;
}


void display(struct CList *list) {
    if (list->last_index == -1) {
        printf("\nList is empty.\n");
        return;
    }
    printf("List: ");
    for (int i = 0; i <= list->last_index; i++)
        printf("%d ", list->items[i]);
    printf("\n");
}

int main(void) {
    struct CList list = {.last_index = -1};
    int x, option;

    do {
        printf("\n1. Add an item\n2. Delete an item\n3. Display list\n4. Exit\nChoose: ");
        scanf("%d", &option);

        switch (option) {
        case 1:
            printf("Enter value: ");
            scanf("%d", &x);
            insert(&list, x);
            break;
        case 2:
            removeItem(&list);
            break;
        case 3:
            display(&list);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid option\n");
        }
    } while (1);
}
