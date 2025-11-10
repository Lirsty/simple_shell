#ifndef _PARSER_H_
#define _PARSER_H_

#define MAX_CMDS_PER_PIPELINE 16

typedef struct token_list_st {
    char *base;
    char *tokens[256];
    int count;
} token_list_t;

typedef struct cmd_st {
    char *argv[128];
    char *in_redir;
    char *out_redir;
} cmd_t;

typedef struct pipeline_st {
    cmd_t cmds[MAX_CMDS_PER_PIPELINE];
    int cmd_count;
    int background;
} pipeline_t;

typedef struct command_line_st {
    pipeline_t pipelines[16];
    int count;
} command_line_t;

typedef struct parse_unit_st {
    token_list_t tl;
    command_line_t cl;
} parse_unit_t;

int parse_unit_init(parse_unit_t *pu, const char *line);
void parse_unit_free(parse_unit_t *pu);

int tokenize(const char *line, token_list_t *tl);
int parse_command_line(token_list_t *tl, command_line_t *cl);

#endif /* _PARSER_H_ */