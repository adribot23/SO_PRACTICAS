#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

pid_t launch_command(char **argv)
{

    pid_t pid;
    if ((pid = fork()) == -1)
    {
        perror("Error al hacer fork");

        exit(EXIT_FAILURE);
    }
    if (pid == 0)
    {
        execvp(argv[0], argv);

        perror("Error al hacer execvp");
        exit(EXIT_FAILURE);
    }

    return pid;
}

char **parse_command(const char *cmd, int *argc)
{
    // Allocate space for the argv array (initially with space for 10 args)
    size_t argv_size = 10;
    const char *end;
    size_t arg_len;
    int arg_count = 0;
    const char *start = cmd;
    char **argv = malloc(argv_size * sizeof(char *));

    if (argv == NULL)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    while (*start && isspace(*start))
        start++; // Skip leading spaces

    while (*start)
    {
        // Reallocate more space if needed
        if (arg_count >= argv_size - 1)
        { // Reserve space for the NULL at the end
            argv_size *= 2;
            argv = realloc(argv, argv_size * sizeof(char *));
            if (argv == NULL)
            {
                perror("realloc");
                exit(EXIT_FAILURE);
            }
        }

        // Find the start of the next argument
        end = start;
        while (*end && !isspace(*end))
            end++;

        // Allocate space and copy the argument
        arg_len = end - start;
        argv[arg_count] = malloc(arg_len + 1);

        if (argv[arg_count] == NULL)
        {
            perror("malloc");
            exit(EXIT_FAILURE);
        }
        strncpy(argv[arg_count], start, arg_len);
        argv[arg_count][arg_len] = '\0'; // Null-terminate the argument
        arg_count++;

        // Move to the next argument, skipping spaces
        start = end;
        while (*start && isspace(*start))
            start++;
    }

    argv[arg_count] = NULL; // Null-terminate the array

    (*argc) = arg_count; // Return argc

    return argv;
}

void free_argv(char **argv)
{
    for (int i = 0; argv[i] != NULL; i++)
        free(argv[i]);
    free(argv);
}

int main(int argc, char *argv[])
{
    char **cmd_argv;
    int cmd_argc;
    int opt, status, pid;

    while ((opt = getopt(argc, argv, "x:s:")) != -1)
    {
        switch (opt)
        {
        case 'x':
            cmd_argv = parse_command(optarg, &cmd_argc);

            pid = launch_command(cmd_argv);
            if (waitpid(pid, &status, 0) == -1)
            {
                perror("error al esperar al proceso hijo");
                free_argv(cmd_argv);
                exit(EXIT_FAILURE);
            }
            if (WIFEXITED(status))
                printf("El hijo terminó normalmente con código de salida: %d\n", WEXITSTATUS(status));
            else if (WIFSIGNALED(status))
                printf("El hijo terminó por una señal: %d\n", WTERMSIG(status));

            free(cmd_argv); // Liberar la memoria del array de argumentos
            break;

        case 's':
            FILE *file;
            char str[1024];
            if ((file = fopen(optarg, "r")) == NULL)
            {
                printf("error al abrir %s \n", optarg);
                exit(EXIT_FAILURE);
            }
            while (fgets(str, sizeof(str), file) != NULL)
            {
                // Eliminar el salto de línea final, si existe
                size_t len = strlen(str);
                if (len > 0 && line[len - 1] == '\n')
                {
                    line[len - 1] = '\0';
                }

                cmd_argv = parse_command(str, &cmd_argc);
                pid = launch_command(cmd_argv);

                if (waitpid(pid, &status, 0) == -1)
                {
                    perror("error al esperar al proceso hijo");
                    free_argv(cmd_argv);
                    fclose(file);
                    exit(EXIT_FAILURE);
                }
                free_argv(cmd_argv);
            }
            if (ferror(file) != 0)
            {
                perror("error en el fgets");
                fclose(file);
                exit(EXIT_FAILURE);
            }
            fclose(file);
            break;
        default:

            printf("parametros no validos %s \n", argv[1]);
            exit(EXIT_FAILURE);
            break;
        }
    }

    return EXIT_SUCCESS;
}