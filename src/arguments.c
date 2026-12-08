#include "arguments.h"

#include <string.h>

#include "operations.h"
#include "print.h"

typedef enum
{
    OP_HELP,
    OP_LIST,
    OP_LIST_USER,
    OP_LIST_AUR,
    OP_INSTALL,
    OP_UPDATE,
    OP_REMOVE,
    OP_REMOVE_UNUSED
} OperationID;

typedef struct
{
    const char *string;
    const OperationID id;
} OperationToken;

int handle_arguments(int argc, char **argv)
{
    if (argc <= 1)
    {
        print_invalid_options();
        return 1;
    }

    static const OperationToken operations[] = {
        {"h", OP_HELP},           {"help", OP_HELP},
        {"l", OP_LIST},           {"list", OP_LIST},
        {"la", OP_LIST_AUR},      {"list-aur", OP_LIST_AUR},
        {"lu", OP_LIST_USER},     {"list-user", OP_LIST_USER},
        {"i", OP_INSTALL},        {"install", OP_INSTALL},
        {"u", OP_UPDATE},         {"update", OP_UPDATE},
        {"r", OP_REMOVE},         {"remove", OP_REMOVE},
        {"ru", OP_REMOVE_UNUSED}, {"remove-unused", OP_REMOVE_UNUSED}};
    static const int operations_size = sizeof(operations) / sizeof(OperationToken);

    for (int i = 0; i < operations_size; ++i)
    {
        if (strcmp(argv[1], operations[i].string) == 0)
        {
            switch (operations[i].id)
            {
            case OP_HELP:
                return operation_help();
            case OP_LIST:
                return operation_list();
            case OP_LIST_AUR:
                return operation_list_aur();
            case OP_LIST_USER:
                return operation_list_user();
            case OP_INSTALL:
                return operation_install(argv + 2, argc - 2);
            case OP_UPDATE:
                return operation_update();
            case OP_REMOVE:
                return operation_remove(argv + 2, argc - 2);
            case OP_REMOVE_UNUSED:
                return operation_remove_unused();
            }
        }
    }

    print_invalid_options();
    return 1;
}
