#include "parser.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int tokenize(const char *line, token_list_t *tl) 
{
    tl->count = 0;
    tl->base = strdup(line);
    if (!tl->base) 
    {
        perror("strdup");
        return -1;
    }

    char *p = tl->base;
    while (*p) 
    {
        while (*p == ' ' || *p == '\t' || *p == '\n')
            *p++ = '\0';

        if (*p == '\0')
            break;

        if (strchr("|<>&", *p)) 
        {
            tl->tokens[tl->count++] = p;
            p++;
            continue;
        }

        tl->tokens[tl->count++] = p;
        while (*p && !strchr(" \t\n|<>&", *p))
            p++;

        if (*p) *p++ = '\0';
    }

    return tl->count;
}

int parse_command_line(token_list_t *tl, command_line_t *cl) 
{
    cl->count = 0;
    pipeline_t *pl = NULL;
    cmd_t *cmd = NULL;
    int arg_index = 0;

    for (int i = 0; i < tl->count; ++i) 
    {
        char *tok = tl->tokens[i];

        if (!pl)
        {
            pl = &cl->pipelines[cl->count++];
            pl->cmd_count = 0;
            pl->background = 0;
            for (int j = 0; j < MAX_CMDS_PER_PIPELINE; j++)
                memset(&pl->cmds[j], 0, sizeof(cmd_t));

            cmd = &pl->cmds[pl->cmd_count++];
            arg_index = 0;
        }

        if (strcmp(tok, "|") == 0) 
        {
            cmd->argv[arg_index] = NULL;
            cmd = &pl->cmds[pl->cmd_count++];
            arg_index = 0;
        } 
        else if (strcmp(tok, "&") == 0) 
        {
            cmd->argv[arg_index] = NULL;
            pl->background = 1;
            pl = NULL;
        } 
        else if (strcmp(tok, ";") == 0) 
        {
            cmd->argv[arg_index] = NULL;
            pl = NULL;
        } 
        else if (strcmp(tok, ">") == 0 || strcmp(tok, "<") == 0)
        {
            if (i + 1 < tl->count) 
            {
                if (strcmp(tok, ">") == 0)
                    cmd->out_redir = tl->tokens[++i];
                else
                    cmd->in_redir = tl->tokens[++i];
            } 
            else 
            {
                fprintf(stderr, "parse error: expected filename after '%s'\n", tok);
                return -1;
            }
        }
        else {
            cmd->argv[arg_index++] = tok;
        }
    }

    if (cmd) cmd->argv[arg_index] = NULL;

    return cl->count;
}

int parse_unit_init(parse_unit_t *pu, const char *line) 
{
    if (tokenize(line, &pu->tl) < 0)
        return -1;

    if (parse_command_line(&pu->tl, &pu->cl) < 0)
        return -1;

    return 0;
}


void parse_unit_free(parse_unit_t *pu) 
{
    free(pu->tl.base);
}
