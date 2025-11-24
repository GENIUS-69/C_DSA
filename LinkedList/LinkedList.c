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
		printf("The given previous node can't be null");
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
	return;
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
		return;
	prev->next = temp->next;

	free(temp);
}

int searchNode(struct Node **head_ref, int key)
{
	struct Node *current = *head_ref;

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
	while (node != NULL)
	{
		printf("%d ", node->data);
		node = node->next;
	}
}

void sorting(struct Node **head_ref)
{
	struct Node *current = *head_ref, *index = NULL;
	int temp;

	if (head_ref == NULL)
		return;
	else
	{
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
	insertAtEnd(&head1, 10);
	insertAtBegining(&head1, 2);
	insertAtBegining(&head1, 3);
	insertAtBegining(&head1, 4);
	insertAfter(head1->next, 5);

	insertAtEnd(&head2, 10);
	insertAtEnd(&head2, 20);
	insertAtEnd(&head2, 30);
	insertAtEnd(&head2, 40);

	printf("\nLinked List: ");
	printList(head1);

	deleteNode(&head1, 3);
	printf("\nAfter Deletion: ");
	printList(head1);

	int item = 4;
	if (searchNode(&head1, item))
	{
		printf("\n%d is found.", item);
	}
	else
	{
		printf("\nItem not Found.");
	}

	sorting(&head1);
	sorting(&head2);

	printf("\nSorted List1: ");
	printList(head1);
	printf("\nSorted List2: ");
	printList(head2);

	struct Node *mergedList = mergeList(head1, head2);
	printf("\nMerged List: ");
	printList(mergedList);

	return 0;
}