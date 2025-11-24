#include <stdio.h>
#include <stdlib.h>

#define MAX 5

struct Book
{
  int type;
  struct Book *next;
};

struct BookData
{
  int arr[MAX];
  int count;
};

struct Book *createNewBookNode(int new_data)
{
  struct Book *new_node = (struct Book *)malloc(sizeof(struct Book));
  if (new_node == NULL)
  {
    return NULL;
  }
  new_node->type = new_data;
  new_node->next = NULL;
  return new_node;
}

void insertBook(struct Book **head_ref, struct BookData *book_data, int new_data)
{
  if (new_data < 1 || new_data > MAX)
  {
    printf("Error: Invalid book type. Type must be between 1 and %d.\n", MAX);
    return;
  }

  struct Book *new_node = createNewBookNode(new_data);
  if (new_node == NULL)
  {
    perror("Failed to allocate memory for a new book node");
    return;
  }

  new_node->next = *head_ref;
  *head_ref = new_node;

  book_data->arr[new_data - 1]++;
  book_data->count++;

  printf("Book of type %d inserted successfully.\n", new_data);
}

void printBookCounts(struct BookData *book_data)
{
  if (book_data->count == 0)
  {
    printf("No books have been added yet.\n");
    return;
  }

  printf("\n--- Book Category Counts ---\n");
  for (int i = 0; i < MAX; i++)
  {
    printf("Category %d -> %d books\n", i + 1, book_data->arr[i]);
  }
  printf("Total Books -> %d\n", book_data->count);
}

void freeList(struct Book **head_ref)
{
  struct Book *current = *head_ref;
  struct Book *next_node;
  while (current != NULL)
  {
    next_node = current->next;
    free(current);
    current = next_node;
  }
  *head_ref = NULL;
}

int main()
{
  struct Book *bookListHead = NULL;
  struct BookData bookData = {{0}, 0};

  int bookType, choice;

  printf("\n--- Book Management System ---\n");
  while (1)
  {
    printf("1. Insert Book\n");
    printf("2. Print Book Counts\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
      printf("Enter book type (1 to %d): ", MAX);
      scanf("%d", &bookType);
      insertBook(&bookListHead, &bookData, bookType);
      break;
    case 2:
      printBookCounts(&bookData);
      break;
    case 3:
      printf("Exiting program. Freeing memory...\n");
      freeList(&bookListHead);
      return 0;
    default:
      printf("Invalid choice. Please try again.\n");
      break;
    }
  }

  return 0;
}