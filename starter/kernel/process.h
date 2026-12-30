#ifndef MARKOS_PROCESS_H
#define MARKOS_PROCESS_H

#define MAX_PROCESSES 16

struct process {
    int pid;
    int state;
    char name[32];
    unsigned int stack_ptr;
};

void process_init(void);
int process_create(const char *name);
int process_schedule(void);

#endif
