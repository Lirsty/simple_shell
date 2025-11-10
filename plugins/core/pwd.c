#include <stdio.h>
#include <unistd.h>
#include "shell.h"
#include "plugin.h"

int pwd_cmd(plugin_t *self, const char **argv)
{
    (void)self;
    (void)argv;
    char cwd[4096];
    if (getcwd(cwd, sizeof(cwd)))
        printf("%s\n", cwd);
    return 0;
}
