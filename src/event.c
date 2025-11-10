#include "event.h"
#include "plugin.h"
#include "shell.h"
#include "parser.h"
#include <string.h>
#include <stdlib.h> 

static inline void
__trigger_event(shell_t *sh, int event_type, event_data_t *data) 
{
    for (int i = 0; i < sh->plugin_count; i++)
    {
        plugin_t *p = sh->plugins[i];
        if (p->handlers[event_type])
            p->handlers[event_type](p, sh, data);
    }
}

void trigger_on_enter(shell_t *sh, const char *line) 
{
    event_data_t data;
    data.on_enter.line = line;
    __trigger_event(sh, EVENT_ON_ENTER, &data);
}

static inline void
pipeline_to_string(const pipeline_t *pl, char *buf, size_t size)
{
    buf[0] = '\0';
    for (int i = 0; i < pl->cmd_count; i++) 
    {
        const cmd_t *cmd = &pl->cmds[i];
        for (int j = 0; cmd->argv[j]; j++) 
        {
            strncat(buf, cmd->argv[j], size - strlen(buf) - 1);
            if (cmd->argv[j+1]) strncat(buf, " ", size - strlen(buf) - 1);
        }

        if (i + 1 < pl->cmd_count)
            strncat(buf, " | ", size - strlen(buf) - 1);
    }

    if (pl->background)
        strncat(buf, " &", size - strlen(buf) - 1);
}
void trigger_new_bgjob(shell_t *sh, pid_t pid, const pipeline_t *pl) 
{
    if (!pl) return;

    char cmdline[1024];
    pipeline_to_string(pl, cmdline, sizeof(cmdline));

    event_data_t data;
    data.new_bgjob.pid = pid;
    data.new_bgjob.cmd = cmdline;

    __trigger_event(sh, EVENT_NEW_BGJOB, &data);
}

void trigger_on_key(shell_t *sh, char c, char *buf, int *pos, int *len) 
{
    event_data_t data;
    data.key_event.key = c;
    data.key_event.line_buf = buf;
    data.key_event.pos = pos;
    data.key_event.len = len;
    __trigger_event(sh, EVENT_ON_KEY, &data);
}