#include "process.h"

#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

// https://cmu-sei.github.io/secure-coding-standards/sei-cert-c-coding-standard/rules/environment-env/env33-c
int start_process(const char *name, const char *const *arguments, int arg_count)
{
    char **args = (char **)malloc((arg_count + 2) * sizeof(char *));
    if (!args)
    {
        return 1;
    }

    args[0] = (char *)name;
    for (int i = 0; i < arg_count; ++i)
    {
        args[i + 1] = (char *)arguments[i];
    }
    args[arg_count + 1] = NULL;

    pid_t pid = fork();

    if (pid == 0)
    {
        execvp(args[0], args);
        _exit(127);
    }

    free(args);

    int status = 0;
    waitpid(pid, &status, 0);

    if (!(WIFEXITED(status) && !WEXITSTATUS(status)))
    {
        return 1;
    }
    return 0;
}

int start_system(const char *command) { return system(command) ? 1 : 0; }
