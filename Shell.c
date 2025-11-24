#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <time.h>

#define TOK_DELIM " \t\r\n"
#define RED "\033[0;31m"
#define BLUE "\033[1;34m"
#define RESET "\033[0m"
#define TK_BUFF_SIZE 64

char *read_line();
char **split_line(char *line);
int dash_exit(char **args);
int dash_execute(char **args);
void loop();
int execute_builtin(char **args);
void execute_with_pipe(char **args);
int contains_pipe(char **args);
void print_prompt();

int dash_execute(char **args)
{
    int background = 0;
    int status;
    int last = 0;

    if (args[0] == NULL) // Empty command
        return 1;

    if (strcmp(args[0], "exit") == 0)
        return dash_exit(args);

    // Check if background execution (&)
    while (args[last] != NULL)
        last++;
    if (last > 0 && strcmp(args[last - 1], "&") == 0)
    {
        background = 1;
        args[last - 1] = NULL;
    }

    // Check if built-in command
    if (execute_builtin(args))
        return 1;

    // Check for pipe
    if (contains_pipe(args))
    {
        execute_with_pipe(args);
        return 1;
    }

    pid_t cpid = fork();

    if (cpid == 0)
    {
        // Child process

        // Check for output redirection
        for (int i = 0; args[i] != NULL; i++)
        {
            if (strcmp(args[i], ">") == 0 || strcmp(args[i], ">>") == 0)
            {
                int append = (strcmp(args[i], ">>") == 0);
                int fd = open(args[i + 1], append ? (O_WRONLY | O_CREAT | O_APPEND) : (O_WRONLY | O_CREAT | O_TRUNC), 0644);
                if (fd < 0)
                {
                    perror("open");
                    exit(EXIT_FAILURE);
                }
                dup2(fd, STDOUT_FILENO);
                close(fd);
                args[i] = NULL;
            }
            else if (strcmp(args[i], "<") == 0)
            {
                int fd = open(args[i + 1], O_RDONLY);
                if (fd < 0)
                {
                    perror("open");
                    exit(EXIT_FAILURE);
                }
                dup2(fd, STDIN_FILENO);
                close(fd);
                args[i] = NULL;
            }
        }

        if (execvp(args[0], args) < 0)
        {
            printf(RED "dash++: command not found: %s\n" RESET, args[0]);
        }
        exit(EXIT_FAILURE);
    }
    else if (cpid < 0)
    {
        printf(RED "Error forking" RESET "\n");
    }
    else
    {
        if (!background)
            waitpid(cpid, &status, 0);
        else
            printf("[1] %d\n", cpid); // Background PID
    }

    return 1;
}

int dash_exit(char **args)
{
    return 0; // Exit shell
}

char **split_line(char *line)
{
    int buffsize = TK_BUFF_SIZE, position = 0;
    char **tokens = malloc(buffsize * sizeof(char *));
    char *token;

    if (!tokens)
    {
        fprintf(stderr, RED "dash++: Allocation error" RESET "\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, TOK_DELIM);
    while (token != NULL)
    {
        tokens[position] = token;
        position++;

        if (position >= buffsize)
        {
            buffsize += TK_BUFF_SIZE;
            tokens = realloc(tokens, buffsize * sizeof(char *));
            if (!tokens)
            {
                fprintf(stderr, RED "dash++: Allocation error" RESET "\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, TOK_DELIM);
    }
    tokens[position] = NULL;
    return tokens;
}

char *read_line()
{
    int buffsize = 1024;
    int position = 0;
    char *buffer = malloc(sizeof(char) * buffsize);
    int c;

    if (!buffer)
    {
        fprintf(stderr, RED "dash++: Allocation error" RESET "\n");
        exit(EXIT_FAILURE);
    }

    while (1)
    {
        c = getchar();
        if (c == EOF || c == '\n')
        {
            buffer[position] = '\0';
            return buffer;
        }
        else
        {
            buffer[position] = c;
        }
        position++;

        if (position >= buffsize)
        {
            buffsize += 1024;
            buffer = realloc(buffer, buffsize);
            if (!buffer)
            {
                fprintf(stderr, RED "dash++: Allocation error" RESET "\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}

void loop()
{
    char *line;
    char **args;
    int status = 1;

    do
    {
        print_prompt();
        line = read_line();
        args = split_line(line);
        status = dash_execute(args);
        free(line);
        free(args);
    } while (status);
}

// --------- Built-in commands ---------
int execute_builtin(char **args)
{
    if (strcmp(args[0], "mydate") == 0)
    {
        time_t t = time(NULL);
        struct tm tm = *localtime(&t);
        printf("%04d-%02d-%02d %02d:%02d:%02d\n",
               tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
               tm.tm_hour, tm.tm_min, tm.tm_sec);
        return 1;
    }
    return 0;
}

// --------- Pipe support ---------
int contains_pipe(char **args)
{
    for (int i = 0; args[i] != NULL; i++)
        if (strcmp(args[i], "|") == 0)
            return 1;
    return 0;
}

void execute_with_pipe(char **args)
{
    int pipe_index = 0;
    while (args[pipe_index] != NULL && strcmp(args[pipe_index], "|") != 0)
        pipe_index++;

    args[pipe_index] = NULL;
    char **args1 = args;
    char **args2 = &args[pipe_index + 1];

    int fd[2];
    pipe(fd);
    pid_t p1 = fork();
    if (p1 == 0)
    {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        if (execvp(args1[0], args1) < 0)
        {
            perror("dash++");
            exit(EXIT_FAILURE);
        }
    }

    pid_t p2 = fork();
    if (p2 == 0)
    {
        dup2(fd[0], STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);
        if (execvp(args2[0], args2) < 0)
        {
            perror("dash++");
            exit(EXIT_FAILURE);
        }
    }

    close(fd[0]);
    close(fd[1]);
    waitpid(p1, NULL, 0);
    waitpid(p2, NULL, 0);
}

// --------- Prompt ---------
void print_prompt()
{
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    char *user = getenv("USER");
    if (!user)
        user = "user";
    printf(BLUE "%s@%s" RESET " > ", user, cwd);
}

// --------- Main ---------
int main()
{
    loop();
    return 0;
}
