#include <stdio.h>
#include <stdlib.h>

struct Node
{
  int data;
  struct Node *prev; 
  struct Node *next;
};

struct Node *createNewNode(int new_data)
{
  struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
  if (new_node == NULL)
  {
    perror("Failed to allocate memory for new node");
    exit(EXIT_FAILURE);
  }
  new_node->data = new_data;
  new_node->prev = NULL;
  new_node->next = NULL;
  return new_node;
}

void insertAtBegining(struct Node **head_ref, int new_data)
{
  struct Node *new_node = createNewNode(new_data);
  new_node->next = (*head_ref);

  if ((*head_ref) != NULL)
    (*head_ref)->prev = new_node;

  (*head_ref) = new_node;
}

void insertAfter(struct Node *prev_node, int new_data)
{
  if (prev_node == NULL)
  {
    printf("The given previous node can't be NULL\n");
    return;
  }

  struct Node *new_node = createNewNode(new_data);

  new_node->next = prev_node->next;
  new_node->prev = prev_node;

  prev_node->next = new_node;

  if (new_node->next != NULL)
    new_node->next->prev = new_node;
}

void insertAtEnd(struct Node **head_ref, int new_data)
{
  struct Node *new_node = createNewNode(new_data);
  struct Node *last = *head_ref;

  if (*head_ref == NULL)
  {
    *head_ref = new_node;
    return;
  }

  while (last->next != NULL)
  {
    last = last->next;
  }

  last->next = new_node;
  new_node->prev = last;
}

void deleteNode(struct Node **head_ref, int key)
{
  struct Node *current = *head_ref;

  if (*head_ref == NULL)
  {
    printf("List is empty. Node with value %d not found.\n", key);
    return;
  }

  while (current != NULL && current->data != key)
  {
    current = current->next;
  }

  if (current == NULL)
  {
    printf("Node with value %d not found.\n", key);
    return;
  }

  if (*head_ref == current)
    *head_ref = current->next;

  if (current->next != NULL)
    current->next->prev = current->prev;

  if (current->prev != NULL)
    current->prev->next = current->next;

  free(current);
}

int searchNode(struct Node *head_ref, int key)
{
  struct Node *current = head_ref;
  while (current != NULL)
  {
    if (current->data == key)
      return 1;
    current = current->next;
  }
  return 0;
}

void printList(struct Node *node)
{
  if (node == NULL)
  {
    printf("List is empty.\n");
    return;
  }
  printf("Forward Traversal: ");
  while (node != NULL)
  {
    printf("%d <-> ", node->data);
    if (node->next == NULL)
    {
      printf("NULL");
    }
    node = node->next;
  }
  printf("\n");
}

void printListReverse(struct Node *head)
{
  if (head == NULL)
  {
    printf("List is empty.\n");
    return;
  }

  struct Node *last = head;
  while (last->next != NULL)
  {
    last = last->next;
  }

  printf("Reverse Traversal: ");
  while (last != NULL)
  {
    printf("%d <-> ", last->data);
    if (last->prev == NULL)
    {
      printf("NULL");
    }
    last = last->prev;
  }
  printf("\n");
}

void sorting(struct Node **head_ref)
{
  struct Node *current = *head_ref, *index = NULL;
  int temp;

  if (*head_ref == NULL)
    return;

  while (current != NULL)
  {
    index = current->next;
    while (index != NULL)
    {
      if (current->data > index->data)
      {
        temp = current->data;
        current->data = index->data;
        index->data = temp;
      }
      index = index->next;
    }
    current = current->next;
  }
}

struct Node *mergeList(struct Node *list1, struct Node *list2)
{
  if (list1 == NULL)
    return list2;
  if (list2 == NULL)
    return list1;

  struct Node *result = NULL;

  if (list1->data <= list2->data)
  {
    result = list1;
    result->next = mergeList(list1->next, list2); // Recursive call
  }
  else
  {
    result = list2;
    result->next = mergeList(list1, list2->next);
  }

  if (result->next != NULL)
  {
    result->next->prev = result;
  } 
  result->prev = NULL; 

  return result;
}

int main()
{
  struct Node *head1 = NULL;
  struct Node *head2 = NULL;
  struct Node *mergedHead = NULL; // Store the merged list head
  int choice, listChoice, value, afterValue;

  while (1)
  {
    printf("\n--- DOUBLE LINKED LIST MENU ---\n");
    printf("1. Insert at Beginning\n");
    printf("2. Insert at End\n");
    printf("3. Insert After\n");
    printf("4. Delete Node\n");
    printf("5. Search Node\n");
    printf("6. Display List (Forward)\n");
    printf("7. Display List (Reverse - Only for DLList)\n"); // Added reverse print
    printf("8. Sort List\n");
    printf("9. Merge List1 & List2\n");
    printf("10. Exit\n");
    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1)
    {
      printf("Invalid input. Exiting.\n");
      return 1; // Indicate an error
    }

    if (choice == 10)
      break;

    if (choice >= 1 && choice <= 8) // Select list for standard operations
    {
      printf("Choose List (1 or 2): ");
      if (scanf("%d", &listChoice) != 1)
      {
        printf("Invalid input. Exiting.\n");
        return 1; // Indicate an error
      }
    }

    // Determine which head pointer to use, except for the merge operation
    struct Node **head_ref = NULL;
    if (choice != 9)
    {
      head_ref = (listChoice == 2) ? &head2 : &head1;
    }

    switch (choice)
    {
    case 1:
      printf("Enter value: ");
      scanf("%d", &value);
      if (head_ref != NULL) { // Ensure head_ref is not NULL before dereferencing
        insertAtBegining(head_ref, value);
      } else {
        printf("Error: No list selected for insertion.\n");
      }
      break;
    case 2:
      printf("Enter value: ");
      scanf("%d", &value);
      if (head_ref != NULL) { // Ensure head_ref is not NULL before dereferencing
        insertAtEnd(head_ref, value);
      } else {
        printf("Error: No list selected for insertion.\n");
      }
      break;
    case 3:
      printf("Enter value after which to insert: ");
      scanf("%d", &afterValue);
      printf("Enter new value: ");
      scanf("%d", &value);
      if (head_ref != NULL)
      {
        struct Node *temp = *head_ref;
        while (temp != NULL && temp->data != afterValue)
          temp = temp->next;
        if (temp != NULL)
          insertAfter(temp, value);
        else
          printf("Node with value %d not found.\n", afterValue);
      }
      else {
        printf("Error: No list selected for insertion.\n");
      }
      break;
    case 4:
      printf("Enter value to delete: ");
      scanf("%d", &value);
      if (head_ref != NULL) {
        deleteNode(head_ref, value);
      } else {
        printf("Error: No list selected for deletion.\n");
      }
      break;
    case 5:
      printf("Enter value to search: ");
      scanf("%d", &value);
      if (head_ref != NULL) {
        if (searchNode(*head_ref, value))
          printf("%d found in list %d.\n", value, listChoice);
        else
          printf("%d not found in list %d.\n", value, listChoice);
      } else {
        printf("Error: No list selected for search.\n");
      }
      break;
    case 6:
      if (head_ref != NULL) {
        printList(*head_ref);
      } else {
        printf("Error: No list selected for display.\n");
      }
      break;
    case 7:
      if (head_ref != NULL) {
        printListReverse(*head_ref);
      } else {
        printf("Error: No list selected for reverse display.\n");
      }
      break;
    case 8:
      if (head_ref != NULL) {
        sorting(head_ref);
        printf("List %d sorted.\n", listChoice);
      } else {
        printf("Error: No list selected for sorting.\n");
      }
      break;
    case 9:
    {
      printf("Sorting List 1 and List 2 before merging...\n");
      sorting(&head1);
      sorting(&head2);

      // Merge the lists and store the new head in mergedHead
      mergedHead = mergeList(head1, head2);

      // Since mergeList returns the head of the merged list,
      // we can optionally set head1 (or head2) to the merged list
      // if we want to retain it, or keep it separate as done here.
      printf("Merged Sorted List:\n");
      printList(mergedHead);
      // Optional: printListReverse(mergedHead);

      // IMPORTANT: After merging, list1 and list2 are effectively consumed
      // and their memory is now part of mergedHead. Set original heads to NULL.
      head1 = NULL;
      head2 = NULL;
      break;
    }
    default:
      printf("Invalid choice.\n");
    }
  }

  // Basic cleanup (can be enhanced with a proper cleanup function)
  printf("Exiting program.\n");
  struct Node *current = mergedHead;
  struct Node *next;
  while (current != NULL)
  {
    next = current->next;
    free(current);
    current = next;
  }
  // If mergedHead was not used, cleanup head1 and head2 separately
  if (mergedHead == NULL)
  {
    current = head1;
    while (current != NULL)
    {
      next = current->next;
      free(current);
      current = next;
    }
    current = head2;
    while (current != NULL)
    {
      next = current->next;
      free(current);
      current = next;
    }
  }

  return 0;
}