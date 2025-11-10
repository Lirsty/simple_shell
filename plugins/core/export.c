#include "plugin.h"
#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void expand_env(const char *src, char *dst, size_t dst_size)
{
    const char *p = src;
    char *out = dst;
    size_t left = dst_size - 1;

    while (*p && left > 0)
    {
        if (*p == '$')
        {
            p++;
            const char *start = p;
            while ((*p >= 'A' && *p <= 'Z') ||
                   (*p >= 'a' && *p <= 'z') ||
                   (*p >= '0' && *p <= '9') ||
                   *p == '_')
                p++;

            char name[128];
            size_t len = p - start;
            if (len >= sizeof(name)) len = sizeof(name) - 1;
            strncpy(name, start, len);
            name[len] = '\0';

            const char *val = getenv(name);
            if (!val) val = "";

            size_t vlen = strlen(val);
            if (vlen > left) vlen = left;

            memcpy(out, val, vlen);
            out += vlen;
            left -= vlen;
        }
        else
        {
            *out++ = *p++;
            left--;
        }
    }

    *out = '\0';
}

int export_cmd(plugin_t *p, shell_t *sh, const char **argv)
{
    (void)p;
    (void)sh;

    if (!argv[1])
    {
        fprintf(stderr, "export: usage: export VAR=value\n");
        return -1;
    }

    const char *eq = strchr(argv[1], '=');
    if (!eq)
    {
        fprintf(stderr, "export: invalid format\n");
        return -1;
    }

    size_t var_len = eq - argv[1];
    char var[128] = {0};
    strncpy(var, argv[1], var_len);

    const char *val = eq + 1;
    char expanded[1024];
    expand_env(val, expanded, sizeof(expanded));

    if (setenv(var, expanded, 1) < 0)
    {
        perror("setenv");
        return -1;
    }

    return 0;
}