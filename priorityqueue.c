#include <stdio.h>
#include <stdlib.h>

#define MaxQueue 5

struct priority_queue {
    int items[MaxQueue];
    int size;
};

void enqueue(struct priority_queue *pq, int value);
int dequeue(struct priority_queue *pq);
void display(struct priority_queue *pq);

int main() {
    int option, x;
    char ch = 'y';
    struct priority_queue pq;
    pq.size = 0;

    printf("Priority Queue Operations\n");
    printf("1. Insert item to the queue\n");
    printf("2. Remove highest priority item from the queue\n");
    printf("3. Display items of the queue\n");

    while (ch == 'y' || ch == 'Y') {
        printf("\nEnter your option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter item to the queue: ");
                scanf("%d", &x);
                enqueue(&pq, x);
                break;

            case 2:
                x = dequeue(&pq);
                if (x != -1)
                    printf("The removed item is: %d\n", x);
                break;

            case 3:
                display(&pq);
                break;

            default:
                printf("Invalid option!\n");
        }

        printf("Do you want to continue (y/n)? ");
        scanf(" %c", &ch);
    }

    printf("Program terminated.\n");
    return 0;
}

void enqueue(struct priority_queue *pq, int value) {
    if (pq->size == MaxQueue) {
        printf("Queue is full\n");
        return;
    }
    int i = pq->size - 1;
    while (i >= 0 && pq->items[i] > value) {
        pq->items[i + 1] = pq->items[i];
        i--;
    }
    pq->items[i + 1] = value;
    pq->size++;
    printf("Inserted %d into the queue\n", value);
}

int dequeue(struct priority_queue *pq) {
    if (pq->size == 0) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = pq->items[0];
    for (int i = 1; i < pq->size; i++) {
        pq->items[i - 1] = pq->items[i];
    }
    pq->size--;
    return item;
}

void display(struct priority_queue *pq) {
    if (pq->size == 0) {
        printf("Queue is empty\n");
        return;
    }
    printf("Items of queue are (priority order):\n");
    for (int i = 0; i < pq->size; i++) {
        printf("q[%d] = %d\n", i, pq->items[i]);
    }
}
