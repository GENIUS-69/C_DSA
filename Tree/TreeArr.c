#include <stdio.h>

#define MAX 100

void preorder(int tree[], int index, int n)
{
  if (index >= n || tree[index] == -1)
    return;
  printf("%d ", tree[index]);
  preorder(tree, 2 * index + 1, n);
  preorder(tree, 2 * index + 2, n);
}

void inorder(int tree[], int index, int n)
{
  if (index >= n || tree[index] == -1)
    return;
  inorder(tree, 2 * index + 1, n);
  printf("%d ", tree[index]);
  inorder(tree, 2 * index + 2, n);
}

void postorder(int tree[], int index, int n)
{
  if (index >= n || tree[index] == -1)
    return;
  postorder(tree, 2 * index + 1, n);
  postorder(tree, 2 * index + 2, n);
  printf("%d ", tree[index]);
}      

int main()
{
  int n;
  int tree[MAX];

  printf("Enter number of nodes in the tree: ");
  scanf("%d", &n);

  printf("Enter %d elements (use -1 for no node):\n", n);
  for (int i = 0; i < n; i++)
  {
    scanf("%d", &tree[i]);
  }

  printf("\nPreorder traversal: ");
  preorder(tree, 0, n);

  printf("\nInorder traversal: ");
  inorder(tree, 0, n);

  printf("\nPostorder traversal: ");
  postorder(tree, 0, n);

  printf("\n");
  return 0;
}
