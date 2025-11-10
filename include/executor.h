#ifndef _EXECUTOR_H_
#define _EXECUTOR_H_

#include "shell.h"
#include "parser.h"

int execute_pipeline(struct shell_st *sh, const struct pipeline_st *pl);

#endif /* _EXECUTOR_H_ */