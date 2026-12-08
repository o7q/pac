#include "operations.h"

#include <stdio.h>
#include <stdlib.h>

#include "print.h"
#include "process.h"
#include "utils.h"
#include "version.h"

int operation_help()
{
    printf("pac %s\n\n", VERSION);
    printf("h,  help          | this help screen\n");
    printf("l,  list          | list all packages\n");
    printf("la, list          | list all AUR packages\n");
    printf("lu, list          | list all user installed packages\n");
    printf("i,  install       | install packages\n");
    printf("u,  update        | update all packages\n");
    printf("r,  remove        | remove packages\n");
    printf("ru, remove-unused | remove unused (orphaned) packages\n");

    return 0;
}

int operation_list() { return start_system("yay -Q"); }

int operation_list_aur() { return start_system("yay -Qm"); }

int operation_list_user() { return start_system("yay -Qe"); }

static int start_package_operation(char **packages, int package_count, const char *operation)
{
    if (package_count <= 0)
    {
        print_invalid_options();
        return 1;
    }

    const char **arguments = malloc((package_count + 1) * sizeof(char *));
    if (!arguments)
    {
        return 1;
    }

    const char *first_argument = operation;
    arguments[0]               = first_argument;
    for (int i = 0; i < package_count; ++i)
    {
        arguments[i + 1] = packages[i];
    }

    int result = start_process("yay", arguments, package_count + 1);
    free(arguments);
    return result;
}

int operation_install(char **packages, int package_count)
{
    return start_package_operation(packages, package_count, "-S");
}

int operation_update() { return start_system("yay"); }

int operation_remove(char **packages, int package_count)
{
    return start_package_operation(packages, package_count, "-Rs");
}

int operation_remove_unused() { return start_system("yay -Rs $(yay -Qdtq)"); }
