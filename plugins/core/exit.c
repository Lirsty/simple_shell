#include "plugin.h"
#include "shell.h"

int exit_cmd(plugin_t *self, shell_t *sh, const char **argv) 
{
    (void)self;
    (void)argv;
    sh->running = 0;
    return 0;
}