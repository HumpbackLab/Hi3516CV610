/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef ARGPARSER_H__
#define ARGPARSER_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#define ERR_ARG_WRONG_FMT         2   /* format error */
#define ERR_ARG_UNKOWN_ARG        3 /* Undefined arg */
#define ERR_ARG_NOT_DEFINE_NO_OPT 4/* Undefined NO_OPT Type */
#define ERR_ARG_MULTI_NO_OPT      5/* Undefined NO_OPT Type */

enum ARG_TYPE {
	ARG_TYPE_NO_OPT   =  0, /* lack of opt, only single one arg */
	ARG_TYPE_CHAR     =  1, /* char */
	ARG_TYPE_STRING   =  2, /* string */
	ARG_TYPE_INT      =  3, /* integer */
	ARG_TYPE_FLOAT    =  4, /* float */
	ARG_TYPE_SINGLE   =  5, /* single, no parm */
	ARG_TYPE_HELP     =  6,
	ARG_TYPE_END
};

typedef struct arg_opt_stru {
	char *sz_opt;
	char type;
	char is_set; /* 1: be set, 0 not set */
	char resv;
	char *p_help_msg;
	void *p_value;
} arg_opt_t;

extern int arg_parser(int argc, char **argv, arg_opt_t *opts);
extern void arg_print_help(const arg_opt_t *opts);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* ARGPARSER_H__ */
