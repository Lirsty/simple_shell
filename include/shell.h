#ifndef _SHELL_H_
#define _SHELL_H_

#include <termios.h>
#include <sys/types.h>
#include "plugin.h"

#define MAX_LINE 4096
#define MAX_HISTORY 64
#define MAX_PLUGINS 32

typedef struct shell_st {
    int running;
    int bg_jobs_count;
    
    char hostname[256];
    char username[256];
    char cwd[4096];

    char *history[MAX_HISTORY];
    int history_head;
    int history_count;
    int history_index;

    struct termios orig_termios;

    plugin_t *plugins[MAX_PLUGINS];
    int plugin_count;
} shell_t;

void shell_init(shell_t *sh);
void shell_run(shell_t *sh);
void shell_destory(shell_t *sh);

int shell_register_plugin(shell_t *sh, plugin_t *plugin);

#endif /* _SHELL_H_ */