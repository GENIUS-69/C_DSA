#include <stdio.h>
#include <stdlib.h>

struct Process
{
  int pid;
  int at;  // Arrival Time
  int bt;  // Burst Time
  int ct;  // Completion Time
  int tat; // Turnaround Time
  int wt;  // Waiting Time
  int rt;  // Remaining Time (for SRTF/RR)
  int priority;
};

// Function prototypes
void FCFS(struct Process p[], int n);
void SJF(struct Process p[], int n);
void Priority(struct Process p[], int n);
void SRTF(struct Process p[], int n);
void RoundRobin(struct Process p[], int n, int tq);

// Utility function to swap two processes (used in sorting)
void swap(struct Process *a, struct Process *b)
{
  struct Process temp = *a;
  *a = *b;
  *b = temp;
}

// Function to print process table
void print_table(struct Process p[], int n)
{
  printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
  for (int i = 0; i < n; i++)
    printf("%d\t%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
}

// Function to draw Gantt chart
void gantt_chart(struct Process p[], int n)
{
  printf("\nGantt Chart:\n|");
  for (int i = 0; i < n; i++)
    printf(" P%d |", p[i].pid);
  printf("\n0");
  for (int i = 0; i < n; i++)
    printf("\t%d", p[i].ct);
  printf("\n");
}

// -------------------- FCFS --------------------
void FCFS(struct Process p[], int n)
{
  struct Process temp[n];
  for (int i = 0; i < n; i++)
    temp[i] = p[i]; // Copy array

  // Sort by arrival time
  for (int i = 0; i < n - 1; i++)
    for (int j = i + 1; j < n; j++)
      if (temp[i].at > temp[j].at)
        swap(&temp[i], &temp[j]);

  int current_time = 0;
  for (int i = 0; i < n; i++)
  {
    if (current_time < temp[i].at)
      current_time = temp[i].at;
    temp[i].ct = current_time + temp[i].bt;
    temp[i].tat = temp[i].ct - temp[i].at;
    temp[i].wt = temp[i].tat - temp[i].bt;
    current_time = temp[i].ct;
  }

  printf("\n--- FCFS Scheduling ---");
  print_table(temp, n);
  gantt_chart(temp, n);
}

// -------------------- SJF (Non-preemptive) --------------------
void SJF(struct Process p[], int n)
{
  struct Process temp[n];
  for (int i = 0; i < n; i++)
    temp[i] = p[i];

  int completed = 0, current_time = 0, min_index;
  int is_completed[n];
  for (int i = 0; i < n; i++)
    is_completed[i] = 0;

  while (completed < n)
  {
    int min_bt = 1e9;
    min_index = -1;
    for (int i = 0; i < n; i++)
    {
      if (temp[i].at <= current_time && !is_completed[i] && temp[i].bt < min_bt)
      {
        min_bt = temp[i].bt;
        min_index = i;
      }
    }
    if (min_index == -1)
    {
      current_time++;
      continue;
    }
    temp[min_index].ct = current_time + temp[min_index].bt;
    temp[min_index].tat = temp[min_index].ct - temp[min_index].at;
    temp[min_index].wt = temp[min_index].tat - temp[min_index].bt;
    current_time += temp[min_index].bt;
    is_completed[min_index] = 1;
    completed++;
  }

  printf("\n--- SJF Scheduling ---");
  print_table(temp, n);
  gantt_chart(temp, n);
}

// -------------------- Priority Scheduling (Non-preemptive) --------------------
void Priority(struct Process p[], int n)
{
  struct Process temp[n];
  for (int i = 0; i < n; i++)
    temp[i] = p[i];

  int completed = 0, current_time = 0, max_index;
  int is_completed[n];
  for (int i = 0; i < n; i++)
    is_completed[i] = 0;

  while (completed < n)
  {
    int highest_priority = 1e9;
    max_index = -1;
    for (int i = 0; i < n; i++)
    {
      if (temp[i].at <= current_time && !is_completed[i] && temp[i].priority < highest_priority)
      {
        highest_priority = temp[i].priority;
        max_index = i;
      }
    }
    if (max_index == -1)
    {
      current_time++;
      continue;
    }
    temp[max_index].ct = current_time + temp[max_index].bt;
    temp[max_index].tat = temp[max_index].ct - temp[max_index].at;
    temp[max_index].wt = temp[max_index].tat - temp[max_index].bt;
    current_time += temp[max_index].bt;
    is_completed[max_index] = 1;
    completed++;
  }

  printf("\n--- Priority Scheduling ---");
  print_table(temp, n);
  gantt_chart(temp, n);
}

// -------------------- SRTF (Preemptive SJF) --------------------
void SRTF(struct Process p[], int n)
{
  struct Process temp[n];
  for (int i = 0; i < n; i++)
  {
    temp[i] = p[i];
    temp[i].rt = temp[i].bt;
  }

  int completed = 0, current_time = 0, min_index;
  int is_completed[n];
  for (int i = 0; i < n; i++)
    is_completed[i] = 0;

  while (completed < n)
  {
    int min_rt = 1e9;
    min_index = -1;
    for (int i = 0; i < n; i++)
    {
      if (temp[i].at <= current_time && !is_completed[i] && temp[i].rt < min_rt && temp[i].rt > 0)
      {
        min_rt = temp[i].rt;
        min_index = i;
      }
    }
    if (min_index == -1)
    {
      current_time++;
      continue;
    }
    temp[min_index].rt--;
    current_time++;
    if (temp[min_index].rt == 0)
    {
      temp[min_index].ct = current_time;
      temp[min_index].tat = temp[min_index].ct - temp[min_index].at;
      temp[min_index].wt = temp[min_index].tat - temp[min_index].bt;
      is_completed[min_index] = 1;
      completed++;
    }
  }

  printf("\n--- SRTF Scheduling ---");
  print_table(temp, n);
  gantt_chart(temp, n);
}

// -------------------- Round Robin --------------------
void RoundRobin(struct Process p[], int n, int tq)
{
  struct Process temp[n];
  for (int i = 0; i < n; i++)
  {
    temp[i] = p[i];
    temp[i].rt = temp[i].bt;
  }

  int completed = 0, current_time = 0;
  int queue[n], front = 0, rear = 0, in_queue[n];
  for (int i = 0; i < n; i++)
    in_queue[i] = 0;
  int i = 0;
  queue[rear++] = i;
  in_queue[i] = 1;

  while (completed < n)
  {
    if (front == rear)
    { // queue empty
      current_time++;
      for (int k = 0; k < n; k++)
        if (temp[k].at <= current_time && !in_queue[k] && temp[k].rt > 0)
        {
          queue[rear++] = k;
          in_queue[k] = 1;
        }
      continue;
    }

    i = queue[front++]; // dequeue
    int t = (temp[i].rt > tq) ? tq : temp[i].rt;
    temp[i].rt -= t;
    current_time += t;

    for (int k = 0; k < n; k++)
      if (temp[k].at <= current_time && !in_queue[k] && temp[k].rt > 0)
      {
        queue[rear++] = k;
        in_queue[k] = 1;
      }

    if (temp[i].rt > 0)
      queue[rear++] = i; // requeue if not done
    else
    {
      temp[i].ct = current_time;
      temp[i].tat = temp[i].ct - temp[i].at;
      temp[i].wt = temp[i].tat - temp[i].bt;
      completed++;
    }
  }

  printf("\n--- Round Robin Scheduling (Time Quantum=%d) ---", tq);
  print_table(temp, n);
  gantt_chart(temp, n);
}

// -------------------- Main Function --------------------
int main()
{
  int n, tq;
  printf("Enter number of processes: ");
  scanf("%d", &n);
  struct Process p[n];

  for (int i = 0; i < n; i++)
  {
    p[i].pid = i + 1;
    printf("Enter Arrival Time for P%d: ", i + 1);
    scanf("%d", &p[i].at);
    printf("Enter Burst Time for P%d: ", i + 1);
    scanf("%d", &p[i].bt);
    printf("Enter Priority for P%d (lower value = higher priority): ", i + 1);
    scanf("%d", &p[i].priority);
  }

  FCFS(p, n);
  SJF(p, n);
  Priority(p, n);
  SRTF(p, n);
  printf("Enter Time Quantum for Round Robin: ");
  scanf("%d", &tq);
  RoundRobin(p, n, tq);

  return 0;
}
