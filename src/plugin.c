#include "plugin.h"

int plugin_init( plugin_t *p, const char *name, void *data,
                 void (*init)(plugin_t *), void (*cleanup)(plugin_t *)) 
{
    p->name = name;
    p->cmd_count = 0;
    p->data = data;
    p->init = init;
    p->cleanup = cleanup;
    return 0;
}

int plugin_register_command(plugin_t *p, const char *name, builtin_fn_t fn) 
{
    if (p->cmd_count >= MAX_PLUGIN_FUNCS) 
        return -1;
    p->cmds[p->cmd_count].name = name;
    p->cmds[p->cmd_count].type = PLUGIN_FN_NORMAL;
    p->cmds[p->cmd_count].no_ctx = fn;
    p->cmd_count++;
    return 0;
}

int plugin_register_ctx_command(plugin_t *p, const char *name, builtin_ctx_fn_t fn) 
{
    if (p->cmd_count >= MAX_PLUGIN_FUNCS) 
        return -1;
    p->cmds[p->cmd_count].name = name;
    p->cmds[p->cmd_count].type = PLUGIN_FN_CONTEXT;
    p->cmds[p->cmd_count].with_ctx = fn;
    p->cmd_count++;
    return 0;
}