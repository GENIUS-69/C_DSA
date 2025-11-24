#include <stdio.h>
#define MAX 10
int top = -1, arr[MAX];

void push(int data)
{
    if (top == MAX-1)
    {
        printf("Stack is full");
    }
    else
    {
        top = top + 1;
        arr[top] = data;
    }
}

void pop()
{
    int data;
    if (top == -1)
    {
        printf("Stack is Empty");
        return;
    }
    else
    {
        data = arr[top];
        top = top - 1;
        printf("%d has been pop out", data);
    }
}

void display()
{
    for (int i = top; i >= 0; i--)
    {
        printf("%d|", arr[i]);
    }
}

int main()
{
    int num,n;

    while (1)
    {
        printf("1. Push \n");
        printf("2. Pop \n");
        printf("3. Display \n");
        printf("4. Exit \n");
        printf("Enter Your choice");
        scanf("%d", &num);
        switch (num)
        {
        case 1:
            printf("Enter element you want to insert: ");
            scanf("%d", &n);
            push(n);
            break;
        case 2:
            pop();
            break;
        case 3:
            display();
            break;
        case 4:
            return 0;
            break;

        default:
            printf("Wrong Entry");
            break;
        }
    }
}