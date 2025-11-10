#include "plugin.h"
#include "shell.h"
#include <stdio.h>
#include <stdlib.h>

int echo_cmd(plugin_t *self, const char **argv)
{
    (void)self;

    for (int i = 1; argv[i]; ++i)
    {
        const char *arg = argv[i];
        if (arg[0] == '$')
        {
            const char *val = getenv(arg + 1); 
            printf("%s", val ? val : "");
        }
        else
        {
            printf("%s", arg);
        }

        if (argv[i+1]) printf(" ");
    }
    printf("\n");
    return 0;
}