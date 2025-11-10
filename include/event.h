#ifndef _EVENT_H_
#define _EVENT_H_

#include <sys/types.h>
typedef struct shell_st shell_t;
typedef struct plugin_st plugin_t;

#define EVENT_ON_ENTER 0
#define EVENT_NEW_BGJOB 1
#define EVENT_ON_KEY 2
#define __EVENT_COUNT 3 

typedef struct {
    const char *line;
} on_enter_data_t;

typedef struct {
    pid_t pid;
    const char *cmd;
} new_bgjob_data_t;

typedef struct {
    char key;
    char *line_buf;
    int  *pos;
    int  *len;
} key_event_data_t;

typedef union {
    on_enter_data_t on_enter;
    new_bgjob_data_t new_bgjob;
    key_event_data_t key_event;
} event_data_t;


typedef void (*event_handler_t)
    (plugin_t *plugin, shell_t *sh, event_data_t *data);

void trigger_on_enter(shell_t *sh, const char *line);

typedef struct pipeline_st pipeline_t;
void trigger_new_bgjob(shell_t *sh, pid_t pid, const pipeline_t *pl); 

void trigger_on_key(shell_t *sh, char c, char *buf, int *pos, int *len);

#endif /* _EVENT_H_ */