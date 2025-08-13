#include <stdio.h>
#include <stdlib.h>

#define MaxQueue 5

struct queue {
    int items[MaxQueue];
    int front, rear;
};

void enqueue(struct queue *q, int value);
int dequeue(struct queue *q);
void display(struct queue *q);

int main() {
    int option, x;
    char ch = 'y';
    struct queue q;

    q.front = 0;
    q.rear = 0;

    printf("Circular Queue Operations\n");
    printf("-------------------------\n");
    printf("1. Insert item to the queue\n");
    printf("2. Remove item from the queue\n");
    printf("3. Display items of the queue\n");

    while (ch == 'y' || ch == 'Y') {
        printf("\nEnter your option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter item to the queue: ");
                scanf("%d", &x);
                enqueue(&q, x);
                break;

            case 2:
                x = dequeue(&q);
                if (x != -1)
                    printf("The removed item is: %d\n", x);
                break;

            case 3:
                display(&q);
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

void enqueue(struct queue *q, int value) {
    if ((q->rear + 1) % MaxQueue == q->front) {
        printf("Queue is full\n");
        return;
    }
    q->items[q->rear] = value;
    q->rear = (q->rear + 1) % MaxQueue;
    printf("Inserted %d into the queue\n", value);
}

int dequeue(struct queue *q) {
    if (q->front == q->rear) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->items[q->front];
    q->front = (q->front + 1) % MaxQueue;
    return item;
}

void display(struct queue *q) {
    if (q->front == q->rear) {
        printf("Queue is empty\n");
        return;
    }

    printf("Items of queue are:\n");
    int i = q->front;
    while (i != q->rear) {
        printf("q[%d] = %d\n", i, q->items[i]);
        i = (i + 1) % MaxQueue;
    }
}
