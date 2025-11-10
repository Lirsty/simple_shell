#ifndef _PLUGIN_H_
#define _PLUGIN_H_

#include "event.h"

#define MAX_PLUGIN_FUNCS 32

typedef struct shell_st shell_t;
typedef struct plugin_st plugin_t;

typedef int (*builtin_fn_t)(plugin_t *self, const char **argv);
typedef int (*builtin_ctx_fn_t)(plugin_t *self, shell_t *, const char **argv);

typedef enum {
    PLUGIN_FN_NORMAL,
    PLUGIN_FN_CONTEXT,
} plugin_fn_type_t;

typedef struct {
    const char *name;
    plugin_fn_type_t type;
    union {
        builtin_fn_t no_ctx;
        builtin_ctx_fn_t with_ctx;
    };
} plugin_cmd_t;

typedef struct plugin_st {
    const char *name;

    plugin_cmd_t cmds[MAX_PLUGIN_FUNCS];
    int cmd_count;

    void *data;

    void (*init)(plugin_t *self);
    void (*cleanup)(plugin_t *self);

    event_handler_t handlers[__EVENT_COUNT];
    
} plugin_t;

int plugin_init(plugin_t *p, const char *name, void *data, void (*init)(plugin_t *), void (*cleanup)(plugin_t *));
int plugin_register_command(plugin_t *p, const char *name, builtin_fn_t fn);
int plugin_register_ctx_command(plugin_t *p, const char *name, builtin_ctx_fn_t fn);

#endif /* _PLUGIN_H_ */