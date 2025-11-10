#include "shell.h"
#include "plugin.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cd_cmd(plugin_t *self, shell_t *sh, const char **argv) 
{
    (void)self;
    const char *path = argv[1] ? argv[1] : getenv("HOME");
    if (chdir(path) != 0) {
        perror("cd");
        return -1;
    }
    if (!getcwd(sh->cwd, sizeof(sh->cwd))) strcpy(sh->cwd, "?");
    return 0;
}