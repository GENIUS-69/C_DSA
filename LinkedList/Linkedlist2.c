#include <stdio.h>
#include <stdlib.h>

struct Node
{
  int data;
  struct Node *next;
};

void insertAtBegining(struct Node **head_ref, int new_data)
{
  struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
  new_node->data = new_data;
  new_node->next = (*head_ref);
  (*head_ref) = new_node;
}

void insertAfter(struct Node *prev_node, int new_data)
{
  if (prev_node == NULL)
  {
    printf("The given previous node can't be NULL\n");
    return;
  }

  struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
  new_node->data = new_data;
  new_node->next = prev_node->next;
  prev_node->next = new_node;
}

void insertAtEnd(struct Node **head_ref, int new_data)
{
  struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
  struct Node *last = *head_ref;
  new_node->data = new_data;
  new_node->next = NULL;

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
}

void deleteNode(struct Node **head_ref, int key)
{
  struct Node *temp = *head_ref, *prev;

  if (temp != NULL && temp->data == key)
  {
    *head_ref = temp->next;
    free(temp);
    return;
  }
  while (temp != NULL && temp->data != key)
  {
    prev = temp;
    temp = temp->next;
  }
  if (temp == NULL)
  {
    printf("Node with value %d not found.\n", key);
    return;
  }
  prev->next = temp->next;
  free(temp);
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
  while (node != NULL)
  {
    printf("%d -> ", node->data);
    node = node->next;
  }
  printf("NULL\n");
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
    result->next = mergeList(list1->next, list2);
  }
  else
  {
    result = list2;
    result->next = mergeList(list1, list2->next);
  }
  return result;
}

int main()
{
  struct Node *head1 = NULL;
  struct Node *head2 = NULL;
  int choice, listChoice, value, afterValue;

  while (1)
  {
    printf("\n--- MENU ---\n");
    printf("1. Insert at Beginning\n");
    printf("2. Insert at End\n");
    printf("3. Insert After\n");
    printf("4. Delete Node\n");
    printf("5. Search Node\n");
    printf("6. Display List\n");
    printf("7. Sort List\n");
    printf("8. Merge List1 & List2\n");
    printf("9. Exit\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 9)
      break;

    if (choice != 8) // except merge, we need to choose list
    {
      printf("Choose List (1 or 2): ");
      scanf("%d", &listChoice);
    }

    struct Node **head_ref = (listChoice == 2) ? &head2 : &head1;

    switch (choice)
    {
    case 1:
      printf("Enter value: ");
      scanf("%d", &value);
      insertAtBegining(head_ref, value);
      break;
    case 2:
      printf("Enter value: ");
      scanf("%d", &value);
      insertAtEnd(head_ref, value);
      break;
    case 3:
      printf("Enter value after which to insert: ");
      scanf("%d", &afterValue);
      printf("Enter new value: ");
      scanf("%d", &value);
      {
        struct Node *temp = *head_ref;
        while (temp != NULL && temp->data != afterValue)
          temp = temp->next;
        if (temp != NULL)
          insertAfter(temp, value);
        else
          printf("Node with value %d not found.\n", afterValue);
      }
      break;
    case 4:
      printf("Enter value to delete: ");
      scanf("%d", &value);
      deleteNode(head_ref, value);
      break;
    case 5:
      printf("Enter value to search: ");
      scanf("%d", &value);
      if (searchNode(*head_ref, value))
        printf("%d found in list.\n", value);
      else
        printf("%d not found.\n", value);
      break;
    case 6:
      printList(*head_ref);
      break;
    case 7:
      sorting(head_ref);
      printf("List sorted.\n");
      break;
    case 8:
    {
      sorting(&head1);
      sorting(&head2);
      struct Node *mergedList = mergeList(head1, head2);
      printf("Merged Sorted List: ");
      printList(mergedList);
      break;
    }
    default:
      printf("Invalid choice.\n");
    }
  }

  return 0;
}
