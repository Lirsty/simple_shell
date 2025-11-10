#include "shell.h"
#include "plugin.h"
#include <stdlib.h>

extern plugin_t core_plugin;
extern plugin_t sbg_plugin;
extern plugin_t history_plugin;

int main()
{
    shell_t sh;
    shell_init(&sh);

    shell_register_plugin(&sh, &core_plugin);
    shell_register_plugin(&sh, &sbg_plugin);
    shell_register_plugin(&sh, &history_plugin);

    shell_run(&sh);

    shell_destory(&sh);
    return 0;
}