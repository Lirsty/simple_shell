#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <pwd.h>

#include "parser.h"
#include "executor.h"

static void prompt(shell_t *sh)
{
    const char *home = getenv("HOME");
    const char *display_cwd = sh->cwd;
    static char buf[4096];

    if (home && strncmp(sh->cwd, home, strlen(home)) == 0) {
        snprintf(buf, sizeof(buf), "~%s", sh->cwd + strlen(home));
        display_cwd = buf;
    }

    printf("\033[1;32m" "%s@%s" "\033[0m" ":" "\033[1;34m" "%s" "\033[0m" "$ ",
           sh->username, sh->hostname, display_cwd);
    fflush(stdout);
}

static void enable_raw_mode(shell_t *sh)
{
    struct termios raw;
    tcgetattr(STDIN_FILENO, &sh->orig_termios);
    raw = sh->orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

static void disable_raw_mode(shell_t *sh)
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &sh->orig_termios);
}

static int prompt_len(shell_t *sh)
{
    int len = strlen(sh->username) + 1 + strlen(sh->hostname) + 1;
    const char *home = getenv("HOME");
    if (home && strncmp(sh->cwd, home, strlen(home)) == 0) {
        len += strlen(sh->cwd) - strlen(home) + 1; // account for '~'
    } else {
        len += strlen(sh->cwd);
    }
    len += 2; // ':' + '$'
    return len;
}

static void redraw_line(shell_t *sh, char *line, int len, int pos)
{
    printf("\r");
    prompt(sh);
    printf("%.*s", len, line);
    printf("\033[K");
    printf("\r\033[%dC", prompt_len(sh) + pos);
    fflush(stdout);
}

static void history_free(shell_t *sh)
{
    for (int i = 0; i < sh->history_count; ++i) 
    {
        int idx = (sh->history_head + i) % MAX_HISTORY;
        free(sh->history[idx]);
    }
    sh->history_head = 0;
    sh->history_count = 0;
    sh->history_index = 0;
}

static void history_add(shell_t *sh, const char *line)
{
    int idx = (sh->history_head + sh->history_count) % MAX_HISTORY;

    if (sh->history_count == MAX_HISTORY) 
    {
        free(sh->history[sh->history_head]);
        sh->history_head = (sh->history_head + 1) % MAX_HISTORY;
        idx = (sh->history_head + sh->history_count - 1) % MAX_HISTORY;
    }

    sh->history[idx] = strdup(line);

    if (sh->history_count < MAX_HISTORY)
        sh->history_count++;
}

static const char *history_get(shell_t *sh, int idx)
{
    if (idx < 0 || idx >= sh->history_count) return NULL;
    int real_idx = (sh->history_head + idx) % MAX_HISTORY;
    return sh->history[real_idx];
}


static void readline(shell_t *sh, char *buf)
{
    int len = 0, pos = 0;
    sh->history_index = sh->history_count;

    while (1) {
        char c;
        if (read(STDIN_FILENO, &c, 1) != 1) continue;

        if (c == '\n') {
            buf[len] = '\0';
            printf("\n");
            if (len > 0) history_add(sh, buf);
            break;
        }
        else if (c == 127) { // Backspace
            if (pos > 0) {
                memmove(&buf[pos-1], &buf[pos], len-pos);
                pos--; len--;
                redraw_line(sh, buf, len, pos);
            }
        }
        else if (c == 27) { // escape sequence
            char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) != 1) continue;
            if (read(STDIN_FILENO, &seq[1], 1) != 1) continue;

            if (seq[0] == '[') {
                if (seq[1] == 'C') { if (pos < len) pos++; redraw_line(sh, buf, len, pos); } // Right
                else if (seq[1] == 'D') { if (pos > 0) pos--; redraw_line(sh, buf, len, pos); } // Left
                else if (seq[1] == 'A') { // Up
                    if (sh->history_index > 0) {
                        sh->history_index--;
                        const char *line = history_get(sh, sh->history_index);
                        if (line) {
                            strcpy(buf, line);
                            len = strlen(buf);
                            pos = len;
                            redraw_line(sh, buf, len, pos);
                        }
                    }
                }
                else if (seq[1] == 'B') { // Down
                    if (sh->history_index < sh->history_count-1) {
                        sh->history_index++;
                        const char *line = history_get(sh, sh->history_index);
                        if (line) {
                            strcpy(buf, line);
                            len = strlen(buf);
                            pos = len;
                            redraw_line(sh, buf, len, pos);
                        }
                    } else {
                        buf[0]='\0'; len=pos=0;
                        sh->history_index = sh->history_count;
                        redraw_line(sh, buf, len, pos);
                    }
                }
            }
        }
        else { // insert normal character
            if (len < MAX_LINE-1) {
                memmove(&buf[pos+1], &buf[pos], len-pos);
                buf[pos] = c;
                pos++; len++;
                redraw_line(sh, buf, len, pos);
            }
        }
    }
}

void shell_init(shell_t *sh)
{
    memset(sh, 0, sizeof(*sh));
    gethostname(sh->hostname, sizeof(sh->hostname));
    struct passwd *pw = getpwuid(getuid());
    strncpy(sh->username, pw ? pw->pw_name : "unknown", sizeof(sh->username));    
    if (!getcwd(sh->cwd, sizeof(sh->cwd))) strcpy(sh->cwd, "?");
}

void shell_destory(shell_t *sh)
{
    history_free(sh);
}

int shell_register_plugin(shell_t *sh, plugin_t *plugin)
{
    if (sh->plugin_count >= MAX_PLUGINS) 
        return -1;
    sh->plugins[sh->plugin_count++] = plugin;
    if (plugin->init)
        plugin->init(plugin);
    return 0;
}

void shell_run(shell_t *sh)
{
    sh->running = 1;
    char line[4096];

    enable_raw_mode(sh);

    while (sh->running)
    {
        prompt(sh);

        readline(sh, line);
        trigger_on_enter(sh, line);

        parse_unit_t pu;
        if (parse_unit_init(&pu, line) < 0)
            continue;

        for (int i = 0; i < pu.cl.count; i++)
            execute_pipeline(sh, &pu.cl.pipelines[i]);

        parse_unit_free(&pu);
    }

    disable_raw_mode(sh);
}