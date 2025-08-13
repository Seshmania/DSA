#include <stdio.h>
#include <stdlib.h>

#define MaxQueue 5

struct queue
{
    int items[MaxQueue];
    int front, rear;
};

void enqueue(struct queue *q, int value);
int dequeue(struct queue *q);
void displayQueue(struct queue *q);

int main()
{
    int option, x;
    char ch = 'y';
    struct queue q;
    q.front = 0;
    q.rear = 0;

    printf("Queue Operations\n");
    printf("1. Insert item to queue\n");
    printf("2. Remove item from queue\n");
    printf("3. Display queue\n");

    while (ch == 'y' || ch == 'Y')
    {
        printf("\nEnter your option: ");
        scanf("%d", &option);

        switch (option)
        {
        case 1:
            printf("Enter item to insert: ");
            scanf("%d", &x);
            enqueue(&q, x);
            break;

        case 2:
            x = dequeue(&q);
            if (x != -1)
                printf("Removed item is: %d\n", x);
            break;

        case 3:
            displayQueue(&q);
            break;

        default:
            printf("Invalid option!\n");
        }

        printf("Do you want to continue (y/n)? ");
        scanf(" %c", &ch);
    }

    return 0;
}

void enqueue(struct queue *q, int value)
{
    if (q->rear == MaxQueue)
    {
        if (q->front == 0)
        {
            printf("Queue is full\n");
            return;
        }
        else
        {
            for (int i = q->front; i < q->rear; i++)
            {
                q->items[i - q->front] = q->items[i];
            }
            q->rear -= q->front;
            q->front = 0;
        }
    }
    q->items[q->rear] = value;
    q->rear++;
    printf("Inserted %d into queue\n", value);
}

int dequeue(struct queue *q)
{
    if (q->front == q->rear)
    {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->items[q->front];
    q->front++;
    return item;
}

void displayQueue(struct queue *q)
{
    if (q->front == q->rear)
    {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue items:\n");
    for (int i = q->front; i < q->rear; i++)
    {
        printf("q[%d] = %d\n", i, q->items[i]);
    }
}
