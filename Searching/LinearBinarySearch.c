#include <stdio.h>
#include <stdlib.h>

void LinearSearch(int arr[], int n, int key)
{
  printf("Enter Element to Search");
  scanf("%d", &key);
  for (int i = 0; i < n; i++)
  {
    if (arr[i] == key)
    {
      printf("Element found at index: %d", i);
    }
    else if (arr[i] != key && i == n - 1)
    {
      printf("Element not found!");
    }
  }
}

void BinarySearch(int arr[], int n, int key)
{
  int start = 0, end = n - 1;
  int mid = start + (end - start) / 2;

  while (start < end)
  {
    if (arr[mid] < key)
    {
      start = mid + 1;
    }
    else if (arr[mid] > key)
    {
      end = mid - 1;
    }
    else if (arr[mid] == key)
    {
      printf("element Found at %d", mid);
    }
  }
}

int main()
{
  int arr[] = {33, 6, 24, 48, 10};
  int n = sizeof(arr) / sizeof(arr[0]), key, choice;

  while (1)
  {
    printf("\n1.Linear Search");
    printf("\n2.Binary Search");
    printf("\n3.Exit");
    scanf("%d", &choice);

    printf("\nEnter Value to search:");
    scanf("%d", &key);

    switch (choice)
    {
    case 1:
      LinearSearch(arr, n, key);
      break;

    case 2:
      BinarySearch(arr, n, key);
      break;

    case 3:
      exit(0);
      break;

    default:
      printf("Wrong Choice");
      break;
    }
  }

  return 0;
}