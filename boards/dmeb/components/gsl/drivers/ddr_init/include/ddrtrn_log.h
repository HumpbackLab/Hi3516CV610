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

#ifndef DDR_LOG_H
#define DDR_LOG_H

#include "ddrtrn_training_internal_config.h"

/* ******log level ******************* */
#define DDR_LOG_INFO_STR    "info"
#define DDR_LOG_DEBUG_STR   "debug"
#define DDR_LOG_WARNING_STR "warning"
#define DDR_LOG_ERROR_STR   "error"
#define DDR_LOG_FATAL_STR   "fatal"

#define DDR_LOG_INFO    (1 << 0)
#define DDR_LOG_DEBUG   (1 << 1)
#define DDR_LOG_WARNING (1 << 2)
#define DDR_LOG_ERROR   (1 << 3)
#define DDR_LOG_FATAL   (1 << 4)

/* ******log define ********************************************** */
#if defined(DDR_TRAINING_CMD) && defined(DDR_TRAINING_LOG_CONFIG)
#define ddrtrn_info(fmt...) ddrtrn_training_log(__func__, DDR_LOG_INFO, fmt)
#define ddrtrn_debug(fmt...) ddrtrn_training_log(__func__, DDR_LOG_DEBUG, fmt)
#define ddrtrn_warning(fmt...) ddrtrn_training_log(__func__, DDR_LOG_WARNING, fmt)
#define ddrtrn_error(fmt...) ddrtrn_training_log(__func__, DDR_LOG_ERROR, fmt)
#define ddrtrn_fatal(fmt...) ddrtrn_training_log(__func__, DDR_LOG_FATAL, fmt)
#else
#define ddrtrn_info(fmt...)
#define ddrtrn_debug(fmt...)
#define ddrtrn_warning(fmt...)
#define ddrtrn_error(fmt...)
#define ddrtrn_fatal(fmt...)
#endif /* DDR_TRAINING_CMD && DDR_TRAINING_LOG_CONFIG */
/* ******trace function********************************************** */
void ddrtrn_trace(const char *func_name, const unsigned int *val);
#endif /* DDR_LOG_H */
