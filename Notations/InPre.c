#include <stdio.h>
#include <ctype.h>
#include <string.h>

char stack[100];
int top = -1;

void push(char x)
{
  stack[++top] = x;
}

char pop()
{
  if (top == -1)
    return '\0';
  else
    return stack[top--];
}

char peek()
{
  if (top == -1)
    return '\0';
  return stack[top];
}

int priority(char x)
{
  if (x == '(')
    return 0;
  if (x == '+' || x == '-')
    return 1;
  if (x == '*' || x == '/')
    return 2;
  return 0;
}

void infixToPostfix(const char *exp, char *out)
{
  top = -1;
  out[0] = '\0';
  const char *e = exp;
  char x;

  while (*e != '\0')
  {
    if (isalnum(*e))
    {
      size_t len = strlen(out);
      out[len] = *e;
      out[len + 1] = '\0';
      /* add space separator */
      len = strlen(out);
      out[len] = ' ';
      out[len + 1] = '\0';
    }
    else if (*e == '(')
      push(*e);
    else if (*e == ')')
    {
      while ((x = pop()) != '\0' && x != '(')
      {
        size_t len = strlen(out);
        out[len] = x;
        out[len + 1] = '\0';
        len = strlen(out);
        out[len] = ' ';
        out[len + 1] = '\0';
      }
    }
    else /* operator */
    {
      while (top != -1 && priority(peek()) >= priority(*e))
      {
        x = pop();
        size_t len = strlen(out);
        out[len] = x;
        out[len + 1] = '\0';
        len = strlen(out);
        out[len] = ' ';
        out[len + 1] = '\0';
      }
      push(*e);
    }
    e++;
  }

  while (top != -1)
  {
    x = pop();
    size_t len = strlen(out);
    out[len] = x;
    out[len + 1] = '\0';
    len = strlen(out);
    out[len] = ' ';
    out[len + 1] = '\0';
  }
}

void reverseAndSwapParens(const char *s, char *d)
{
  int l = strlen(s);
  for (int i = 0; i < l; ++i)
  {
    char ch = s[l - 1 - i];
    if (ch == '(')
      ch = ')';
    else if (ch == ')')
      ch = '(';
    d[i] = ch;
  }
  d[l] = '\0';
}

int main()
{
  char exp[200];
  char rev[200];
  char revPost[400];

  printf("Enter the expression : ");
  if (scanf("%199s", exp) != 1)
    return 0;

  reverseAndSwapParens(exp, rev);
  infixToPostfix(rev, revPost);

  char temp[400];
  strcpy(temp, revPost);
  char *tokens[200];
  int count = 0;
  char *tk = strtok(temp, " ");
  while (tk != NULL)
  {
    tokens[count++] = tk;
    tk = strtok(NULL, " ");
  }

  for (int i = count - 1; i >= 0; --i)
  {
    printf("%s", tokens[i]);
    if (i > 0)
      printf(" ");
  }
  printf("\n");

  return 0;
}