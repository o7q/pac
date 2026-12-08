#ifndef PROCESS_H
#define PROCESS_H

int start_process(const char *name, const char *const *arguments, int arg_count);
int start_system(const char* command);

#endif
