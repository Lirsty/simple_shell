#include "executor.h"
#include "plugin.h"

#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

plugin_cmd_t *find_plugin_cmd(shell_t *sh, const char *cmd_name, plugin_t **out_plugin)
{
    for (int i = 0; i < sh->plugin_count; i++) 
    {
        plugin_t *p = sh->plugins[i];
        for (int j = 0; j < p->cmd_count; j++) 
        {
            if (strcmp(p->cmds[j].name, cmd_name) == 0) 
            {
                if (out_plugin) *out_plugin = p;
                return &p->cmds[j];
            }
        }
    }
    return NULL;
}

int execute_pipeline(struct shell_st *sh, const struct pipeline_st *pl)
{
    if (pl->cmd_count == 1 && !pl->background) 
    {
        const cmd_t *cmd = &pl->cmds[0];
        plugin_t *plugin = NULL;
        plugin_cmd_t *pcmd = find_plugin_cmd(sh, cmd->argv[0], &plugin);
        if (pcmd && pcmd->type == PLUGIN_FN_CONTEXT) 
        {
            pcmd->with_ctx(plugin, sh, (const char **)cmd->argv);
            return 0;
        }
    }

    int is_bg_child = 0;
    if (pl->background) 
    {
        pid_t bg_shell = fork();
        if (bg_shell < 0) 
        {
            perror("fork");
            return -1; 
        }
        
        /* parent shell */
        if (bg_shell > 0) 
        {
            trigger_new_bgjob(sh, bg_shell, pl);
            printf("[Process running in background with PID %d]\n", bg_shell);
            sh->bg_jobs_count++;
            return 0;
        }

        is_bg_child = 1;
    }


    int prev_fd = -1;
    int pipe_fd[2];
    pid_t pids[16];

    for (int i=0; i<pl->cmd_count; i++) 
    {
        const cmd_t *cmd = &pl->cmds[i];

        if (i < pl->cmd_count - 1) 
        {
            if (pipe(pipe_fd) == -1) 
            {
                perror("pipe");
                _exit(1); 
            }
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            _exit(1);
        }

        if (pid == 0) 
        {
            if (prev_fd != -1)
            {
                dup2(prev_fd, STDIN_FILENO);
                close(prev_fd); 
            }

            if (i < pl->cmd_count - 1)
            {
                close(pipe_fd[0]);
                dup2(pipe_fd[1], STDOUT_FILENO);
                close(pipe_fd[1]); 
            }

            if (cmd->in_redir) 
            {
                int fd = open(cmd->in_redir, O_RDONLY);
                if (fd < 0) { perror("open in_redir"); _exit(1); }
                dup2(fd, STDIN_FILENO);
                close(fd);
            }

            if (cmd->out_redir) 
            {
                int fd = open(cmd->out_redir, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd < 0) { perror("open out_redir"); _exit(1); }
                dup2(fd, STDOUT_FILENO);
                close(fd);
            }

            plugin_t *plugin = NULL;
            plugin_cmd_t *pcmd = find_plugin_cmd(sh, cmd->argv[0], &plugin);
            if (pcmd) 
            {
                switch (pcmd->type)
                {
                case PLUGIN_FN_NORMAL: 
                    pcmd->no_ctx(plugin, (const char **)cmd->argv);
                    break;
                case PLUGIN_FN_CONTEXT: 
                    pcmd->with_ctx(plugin, sh, (const char **)cmd->argv);
                    break;
                default: break;
                }
                _exit(0);
            }

            execvp(cmd->argv[0], cmd->argv);
            perror("execvp");
            _exit(1);
        }

        pids[i] = pid;

        if (prev_fd != -1) 
            close(prev_fd);

        if (i < pl->cmd_count - 1)
        {
            close(pipe_fd[1]);
            prev_fd = pipe_fd[0];
        }
    }

    if (is_bg_child || !pl->background)
        for (int i = 0; i < pl->cmd_count; ++i)
            waitpid(pids[i], NULL, 0);

    if (pl->background)
        _exit(0);

    return 0;
}