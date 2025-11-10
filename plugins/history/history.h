#ifndef _HISTORY_H_
#define _HISTORY_H_

#include "plugin.h"

#define HISTORY_MAX 256
#define HISTORY_LINE_MAX 1024

typedef struct {
    char *lines[HISTORY_MAX];
    int count;
    int head; 
    int cursor;
    int next_id; 
} history_state_t;

int history_cmd(plugin_t *p, const char **argv);

history_state_t *history_create_state(void);

void history_free_state(history_state_t *st);

void history_add_line(history_state_t *st, const char *line);

const char *history_prev(history_state_t *st);
const char *history_next(history_state_t *st);

#endif /* _HISTORY_H_ */