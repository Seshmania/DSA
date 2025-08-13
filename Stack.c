// Menu driven program with push , pop and display into the stack
#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

struct stack {
    int items[SIZE];
    int top;
};

void push(struct stack *s, int value);
int pop(struct stack *s);
void displayStack(struct stack *s);

int main() {
    int option, x;
    char ch = 'y';
    struct stack s;
    s.top = -1;

    printf("Stack Operations\n");
    printf("1. Push item to stack\n");
    printf("2. Pop item from stack\n");
    printf("3. Display stack\n");

    while (ch == 'y' || ch == 'Y') {
        printf("\nEnter your option: ");
        scanf("%d", &option);

        switch(option) {
            case 1:
                printf("Enter item to push: ");
                scanf("%d", &x);
                push(&s, x);
                break;

            case 2:
                x = pop(&s);
                if (x != -1)
                    printf("Popped item is: %d\n", x);
                break;

            case 3:
                displayStack(&s);
                break;

            default:
                printf("Invalid option!\n");
        }

        printf("Do you want to continue (y/n)? ");
        scanf(" %c", &ch);
    }

    return 0;
}

void push(struct stack *s, int value) {
    if (s->top == SIZE - 1) {
        printf("Stack overflow\n");
        return;
    }
    s->top++;
    s->items[s->top] = value;
    printf("Pushed %d to stack\n", value);
}

int pop(struct stack *s) {
    if (s->top == -1) {
        printf("Stack underflow\n");
        return -1;
    }
    int item = s->items[s->top];
    s->top--;
    return item;
}

void displayStack(struct stack *s) {
    if (s->top == -1) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack items:\n");
    for (int i = s->top; i >= 0; i--) {
        printf("s[%d] = %d\n", i, s->items[i]);
    }
}
