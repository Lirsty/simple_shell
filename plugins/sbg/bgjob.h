#ifndef _BGJOB_H_
#define _BGJOB_H_

#include <sys/types.h>

typedef struct bgjob_st {
    pid_t pid;
    int job_id;
    char *cmd;
    struct bgjob_st *next;
} bgjob_t;

typedef struct {
    bgjob_t *head;
    int next_job_id;
} bgjob_list_t;

void bgjob_list_init(bgjob_list_t *list);
void bgjob_list_cleanup(bgjob_list_t *list);

bgjob_t* bgjob_add(bgjob_list_t *list, pid_t pid, const char *cmd);
void bgjob_remove(bgjob_list_t *list, bgjob_t *job);
void bgjob_check_done(bgjob_list_t *list);

int bgjob_allocate_id(bgjob_list_t *list);
void bgjob_print_list(bgjob_list_t *list);

#endif