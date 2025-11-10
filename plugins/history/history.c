#include "history.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int history_cmd(plugin_t *p, const char **argv)
{
    (void)argv;

    if (!p || !p->data) return -1;
    history_state_t *st = (history_state_t *)p->data;

    int id = st->next_id - st->count;
    for (int i = 0; i < st->count; ++i)
    {
        int idx = (st->head + i) % HISTORY_MAX;
        printf("%5d  %s\n", id++, st->lines[idx]);
    }

    return 0;
}

history_state_t *history_create_state(void)
{
    history_state_t *st = malloc(sizeof(history_state_t));
    if (!st) return NULL;
    memset(st, 0, sizeof(*st));
    return st;
}

void history_free_state(history_state_t *st)
{
    if (!st) return;
    for (int i = 0; i < st->count; ++i)
        free(st->lines[i]);
    free(st);
}

void history_add_line(history_state_t *st, const char *line)
{
    if (st->count < HISTORY_MAX) {
        st->lines[(st->head + st->count) % HISTORY_MAX] = strdup(line);
        st->count++;
    } else {
        free(st->lines[st->head]);
        st->lines[st->head] = strdup(line);
        st->head = (st->head + 1) % HISTORY_MAX;
    }
    st->cursor = st->count;
    st->next_id++;
}

const char *history_prev(history_state_t *st)
{
    if (!st || st->count == 0) return NULL;
    if (st->cursor > 0) st->cursor--;
    return st->lines[st->cursor];
}

const char *history_next(history_state_t *st)
{
    if (!st || st->count == 0) return NULL;
    if (st->cursor < st->count - 1) st->cursor++;
    return st->lines[st->cursor];
}
