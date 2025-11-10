#include "plugin.h"
#include "history.h"
#include <stdlib.h>

static void history_init(plugin_t *self)
{
    if (!self) return;
    self->data = history_create_state();

    plugin_register_command(self, "history", history_cmd);
}

static void history_cleanup(plugin_t *self)
{
    if (!self) return;
    history_free_state(self->data);
    self->data = NULL;
}

static void history_on_enter(plugin_t *p, shell_t *sh, event_data_t *data)
{
    (void)sh;
    if (!p || !p->data || !data) return;
    history_state_t *st = (history_state_t *)p->data;

    const char *line = data->on_enter.line;
    if (!line || line[0] == '\0') return;

    history_add_line(st, line);
}

plugin_t history_plugin = {
    .name = "history",
    .init = history_init,
    .cleanup = history_cleanup,
    .handlers = {
        [EVENT_ON_ENTER] = history_on_enter,
    },
};