#include <stdio.h>
#define MAX 10

int front = -1, rear = -1, arr[MAX];

void enqueue(int data)
{
  if (rear == MAX - 1)
  {
    printf("Queue is full\n");
  }
  else
  {
    if (front == -1) // first element
      front = 0;
    rear++;
    arr[rear] = data;
  }
}

void dequeue()
{
  if (front == -1 || front > rear)
  {
    printf("Queue is empty\n");
  }
  else
  {
    int data = arr[front];
    printf("%d has been dequeued\n", data);
    front++;
  }
}

void display()
{
  if (front == -1 || front > rear)
  {
    printf("Queue is empty\n");
  }
  else
  {
    printf("Queue elements: ");
    for (int i = front; i <= rear; i++)
    {
      printf("%d | ", arr[i]);
    }
    printf("\n");
  }
}

int main()
{
  int num, n;

  while (1)
  {
    printf("\n1. Enqueue \n");
    printf("2. Dequeue \n");
    printf("3. Display \n");
    printf("4. Exit \n");
    printf("Enter your choice: ");
    scanf("%d", &num);

    switch (num)
    {
    case 1:
      printf("Enter element you want to insert: ");
      scanf("%d", &n);
      enqueue(n);
      break;
    case 2:
      dequeue();
      break;
    case 3:
      display();
      break;
    case 4:
      return 0;
    default:
      printf("Wrong Entry\n");
      break;
    }
  }
}
