#ifndef OPERATIONS_H
#define OPERATIONS_H

int operation_help();
int operation_list();
int operation_list_aur();
int operation_list_user();
int operation_install(char **packages, int package_count);
int operation_update();
int operation_remove(char **packages, int package_count);
int operation_remove_unused();

#endif
