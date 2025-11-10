#include "plugin.h"
#include "bgjob.h"
#include <stdio.h>
#include <stdlib.h>

static int sbg_cmd(plugin_t *p, const char **argv) 
{
    (void)argv;

    bgjob_list_t *list = (bgjob_list_t *)p->data;
    if (!list || !list->head) 
    {
        printf("No background processes running.\n");
        return 0;
    }

    bgjob_print_list(list);
    return 0;
}

static void sbg_init(plugin_t *self)
{
    bgjob_list_t *list = malloc(sizeof(bgjob_list_t));
    bgjob_list_init(list);
    self->data = list;

    plugin_register_command(self, "sbg", sbg_cmd);
}

static void sbg_cleanup(plugin_t *self)
{
    if (!self->data) return;
    bgjob_list_cleanup((bgjob_list_t *)self->data);
    free(self->data);
    self->data = NULL;
}

static void sbg_on_enter(plugin_t *p, shell_t *sh, event_data_t *data)
{
    (void)p;
    (void)sh;
    (void)data;
    bgjob_list_t *list = (bgjob_list_t *)p->data;
    if (!list) return;

    bgjob_check_done(list);
}

static void sbg_on_new_bgjob(plugin_t *p, shell_t *sh, event_data_t *data) {
    (void)p;
    (void)sh;
    if (!data) return;

    bgjob_list_t *list = (bgjob_list_t *)p->data;
    if (!list) return;

    bgjob_add(list, data->new_bgjob.pid, data->new_bgjob.cmd);
}

plugin_t sbg_plugin = {
    .name = "sbg",
    .init = sbg_init,
    .cleanup = sbg_cleanup,
    .handlers = {
        [EVENT_ON_ENTER]    = sbg_on_enter,
        [EVENT_NEW_BGJOB]   = sbg_on_new_bgjob,
    },
};