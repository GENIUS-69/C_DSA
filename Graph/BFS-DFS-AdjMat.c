#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int adj[MAX][MAX]; // adjacency matrix
int visited[MAX];  // visited array
int queue[MAX];    // queue for BFS
int front = -1, rear = -1;

// ---------------------- BFS FUNCTION ----------------------
void BFS(int start, int n)
{
  for (int i = 0; i < n; i++)
    visited[i] = 0;

  front = rear = -1;

  // start node
  queue[++rear] = start;
  visited[start] = 1;

  printf("BFS Traversal: ");

  while (front != rear)
  {
    int node = queue[++front];
    printf("%d ", node);

    for (int i = 0; i < n; i++)
    {
      if (adj[node][i] == 1 && visited[i] == 0)
      {
        queue[++rear] = i;
        visited[i] = 1;
      }
    }
  }
  printf("\n");
}

// ---------------------- DFS FUNCTION ----------------------
void DFS_Util(int node, int n)
{
  visited[node] = 1;
  printf("%d ", node);

  for (int i = 0; i < n; i++)
  {
    if (adj[node][i] == 1 && visited[i] == 0)
      DFS_Util(i, n);
  }
}

void DFS(int start, int n)
{
  for (int i = 0; i < n; i++)
    visited[i] = 0;

  printf("DFS Traversal: ");
  DFS_Util(start, n);
  printf("\n");
}

// ---------------------- MAIN PROGRAM ----------------------
int main()
{
  int n;

  printf("Enter number of nodes: ");
  scanf("%d", &n);

  printf("Enter adjacency matrix:\n");
  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < n; j++)
    {
      scanf("%d", &adj[i][j]);
    }
  }

  int start;
  printf("Enter starting node: ");
  scanf("%d", &start);

  BFS(start, n);
  DFS(start, n);

  return 0;
}
