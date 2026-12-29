#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include "cmpe351.h"

typedef struct Process {
    int id;              /* 0-based input order (WT1 -> id 0) */
    int burst;
    int arrival;
    int priority;
    int remaining;
    int start_time;
    int completion_time;
    int waiting_time;
    int started;
    struct Process *next;
} Process;

typedef struct AlgoResult {
    int algo_id;
    Process *wt_head;      /* linked list of waiting times in input order */
    double awt;
    struct AlgoResult *next;
} AlgoResult;

typedef struct Config {
    int quantum;
    char *input_path;
    char *output_path;
} Config;

int parse_args(int argc, char **argv, Config *cfg);
Process *load_processes(const char *path, int *count_out);
Process *clone_list(Process *head);
void free_processes(Process *head);

AlgoResult *run_fcfs(Process *head);
AlgoResult *run_sjf_np(Process *head);
AlgoResult *run_sjf_p(Process *head);
AlgoResult *run_prio_np(Process *head);
AlgoResult *run_prio_p(Process *head);
AlgoResult *run_rr(Process *head, int quantum);

void write_results(FILE *out, AlgoResult *results);
void free_results(AlgoResult *results);

#endif
