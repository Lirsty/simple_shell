#include "bgjob.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void bgjob_list_init(bgjob_list_t *list)
{
    list->head = NULL;
    list->next_job_id = 1;
}

void bgjob_list_cleanup(bgjob_list_t *list)
{
    bgjob_t *cur = list->head;
    while (cur)
    {
        bgjob_t *next = cur->next;
        free(cur->cmd);
        free(cur);
        cur = next;
    }
    list->head = NULL;
}

int bgjob_allocate_id(bgjob_list_t *list)
{
    int id = 1;
    int found;
    for (;;)
    {
        found = 0;
        for (bgjob_t *cur = list->head; cur; cur = cur->next) 
        {
            if (cur->job_id == id)
            {
                found = 1;
                break;
            }
        }
        if (!found) return id;
        id++;
    }
}

bgjob_t* bgjob_add(bgjob_list_t *list, pid_t pid, const char *cmd)
{
    bgjob_t *job = malloc(sizeof(bgjob_t));
    job->pid = pid;
    job->job_id = bgjob_allocate_id(list);
    job->cmd = strdup(cmd);
    job->next = list->head;
    list->head = job;
    return job;
}

void bgjob_remove(bgjob_list_t *list, bgjob_t *job)
{
    bgjob_t **cur = &list->head;
    while (*cur)
    {
        if (*cur == job)
        {
            *cur = job->next;
            free(job->cmd);
            free(job);
            return;
        }
        cur = &(*cur)->next;
    }
}

void bgjob_check_done(bgjob_list_t *list)
{
    bgjob_t *cur = list->head;
    bgjob_t *next;
    int status;

    while (cur)
    {
        next = cur->next;
        pid_t ret = waitpid(cur->pid, &status, WNOHANG);
        if (ret > 0)
        {
            printf("[%d] Done\t%s\n", cur->job_id, cur->cmd);
            bgjob_remove(list, cur);
        }
        cur = next;
    }
}

void bgjob_print_list(bgjob_list_t *list)
{
    if (!list->head) return;

    bgjob_t *cur = list->head;
    bgjob_t *first = list->head;
    bgjob_t *second = list->head->next;

    while (cur)
    {
        char mark = ' ';
        if (cur == first) mark = '+';
        else if (cur == second) mark = '-';

        printf("[%d]%c  PID: %d\t%s\n", cur->job_id, mark, cur->pid, cur->cmd);
        cur = cur->next;
    }
}