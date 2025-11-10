#include "plugin.h"

extern int cd_cmd(plugin_t *self, shell_t *sh, const char **argv);
extern int exit_cmd(plugin_t *self, shell_t *sh, const char **argv);
extern int export_cmd(plugin_t *p, shell_t *sh, const char **argv);
extern int pwd_cmd(plugin_t *self, const char **argv);
extern int echo_cmd(plugin_t *self, const char **argv);

static void core_init(plugin_t *self) 
{
    plugin_register_ctx_command(self, "cd", cd_cmd);
    plugin_register_ctx_command(self, "exit", exit_cmd);
    plugin_register_ctx_command(self, "export", export_cmd);
    
    plugin_register_command(self, "pwd", pwd_cmd);
    plugin_register_command(self, "echo", echo_cmd);
}

static void core_cleanup(plugin_t *self) 
{
    (void)self;
}

plugin_t core_plugin = {
    .name = "core",
    .init = core_init,
    .cleanup = core_cleanup,
};