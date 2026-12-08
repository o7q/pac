#include "print.h"

#include <stdio.h>

void print_invalid_options()
{
    printf("Invalid options were provided, please use the following syntax:\npacup [command] "
           "<argument(s)>\n\nRun \"pac h\" for help");
}
