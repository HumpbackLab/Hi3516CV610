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

#ifndef DDRTRN_CONSOLE_H
#define DDRTRN_CONSOLE_H

#define ALIGN_COUNT 4

static inline int isprint(char c)
{
	return (c >= ' ' && c <= '~');
}
static inline int isspace(char c)
{
	return (c == ' ' || (c >= '\t' && c <= '\r'));
}
static inline int isxdigit(char c)
{
	return ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'));
}
#endif /* DDRTRN_CONSOLE_H */
