/*
 * Copyright (c) 2026 HiSilicon (Shanghai) Technologies Co., Ltd.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "ot_osal.h"
#include "ot_type.h"
#include "ot_common.h"
#include "ot_debug.h"
#include "mod_ext.h"
#include "proc_ext.h"

#ifdef CONFIG_OT_LOG_TRACE_SUPPORT
static td_u32 g_logbuflen = 0;
#endif

struct osal_list_head g_mod_list;

static td_bool check_mod_is_audio(ot_mod_id mod_id)
{
    if (mod_id == OT_ID_AIO || mod_id == OT_ID_AI || mod_id == OT_ID_AO ||
        mod_id == OT_ID_AENC || mod_id == OT_ID_ADEC || mod_id == OT_ID_AB) {
        return TD_TRUE;
    }
    return TD_FALSE;
}

td_char *cmpi_get_module_name(ot_mod_id mod_id)
{
    umap_module *tmp = TD_NULL;

    /* BASE is not registered */
    if (mod_id == OT_ID_BASE) {
        return "base";
    }

    osal_list_for_each_entry(tmp, &g_mod_list, list) {
        if (tmp->mod_id == mod_id) {
            return tmp->mod_name;
        }
    }

    return NULL;
}

td_void *cmpi_get_module_func_by_id(ot_mod_id mod_id)
{
    umap_module *tmp = NULL;
    td_bool find = TD_FALSE;

    osal_list_for_each_entry(tmp, &g_mod_list, list) {
        if (tmp->mod_id == mod_id) {
            find = TD_TRUE;
            break;
        }
    }

    return (find == TD_TRUE) ? tmp->export_funcs : NULL;
}

/* just notify all modules to stop working.
 * after received notice "MOD_NOTICE_STOP", modules will
 * finish the task which is running and then stand by.
 * NOTE! returning from this call do __NOT__ mean
 * the module already stopped! you should invoke query_state
 * to check if the module is really stopped!
 */
td_void cmpi_stop_modules(td_void)
{
    umap_module *tmp = TD_NULL;

    osal_list_for_each_entry_reverse(tmp, &g_mod_list, list) {
        /* control audio somewhere else */
        if (check_mod_is_audio(tmp->mod_id) == TD_TRUE) {
            continue;
        }

        /* is the module registered */
        if (!tmp->pfn_notify) {
            continue;
        }

        tmp->pfn_notify(MOD_NOTICE_STOP);
    }
}

td_void cmpi_stop_modules_for_audio(td_void)
{
    umap_module *tmp = TD_NULL;

    osal_list_for_each_entry_reverse(tmp, &g_mod_list, list) {
        /* only for audio */
        if (check_mod_is_audio(tmp->mod_id) == TD_FALSE) {
            continue;
        }

        /* is the module registered */
        if (!tmp->pfn_notify) {
            continue;
        }

        tmp->pfn_notify(MOD_NOTICE_STOP);
    }
}

/* if all registered modules are free, return 0, otherwise return -1. */
td_s32 cmpi_query_modules(td_void)
{
    umap_module *tmp = TD_NULL;

    mod_state state;

    osal_list_for_each_entry_reverse(tmp, &g_mod_list, list) {
        /* control audio somewhere else */
        if (check_mod_is_audio(tmp->mod_id) == TD_TRUE) {
            continue;
        }

        /* is the module registered */
        if (!tmp->pfn_query_state) {
            continue;
        }

        state = MOD_STATE_BUSY;

        tmp->pfn_query_state(&state);

        if (state == MOD_STATE_FREE) {
            continue;
        }

        OT_TRACE(OT_DBG_INFO, OT_ID_BASE,
                 "MOD [%s] is busy!\n", tmp->mod_name);
        return -1;
    }

    return 0;
}

td_s32 cmpi_query_modules_for_audio(td_void)
{
    umap_module *tmp = TD_NULL;

    mod_state state;

    osal_list_for_each_entry_reverse(tmp, &g_mod_list, list) {
        /* only for audio */
        if (check_mod_is_audio(tmp->mod_id) == TD_FALSE) {
            continue;
        }

        /* is the module registered */
        if (!tmp->pfn_query_state) {
            continue;
        }

        state = MOD_STATE_BUSY;
        tmp->pfn_query_state(&state);
        if (state == MOD_STATE_FREE) {
            continue;
        }

        OT_TRACE(OT_DBG_INFO, OT_ID_BASE, "MOD [%s] is busy!\n", tmp->mod_name);
        return TD_FAILURE;
    }

    return TD_SUCCESS;
}

/* caller must guarantee that this function can _not_
 * be invoked consecutively more than one time without calling
 * cmpi_init_modules.
 */
td_void cmpi_exit_modules(td_void)
{
    umap_module *tmp = TD_NULL;

    osal_list_for_each_entry_reverse(tmp, &g_mod_list, list) {
        /* control audio somewhere else */
        if (check_mod_is_audio(tmp->mod_id) == TD_TRUE) {
            continue;
        }

        /* is the module registered */
        if (!tmp->inited) {
            OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "MOD[%s] already exited!\n",
                     tmp->mod_name);
            continue;
        }

        tmp->pfn_exit();
        tmp->inited = TD_FALSE;

        OT_TRACE(OT_DBG_DEBUG, OT_ID_BASE,
                 "MOD[%s] exit OK!\n", tmp->mod_name);
    }
    cmpi_log_sys_deinit();
}

td_void cmpi_exit_modules_for_audio(td_void)
{
    umap_module *tmp = TD_NULL;

    osal_list_for_each_entry_reverse(tmp, &g_mod_list, list) {
        /* only for audio */
        if (check_mod_is_audio(tmp->mod_id) == TD_FALSE) {
            continue;
        }

        /* is the module registered */
        if (!tmp->inited) {
            OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "MOD[%s] already exited!\n",
                     tmp->mod_name);
            continue;
        }

        tmp->pfn_exit();
        tmp->inited = TD_FALSE;

        OT_TRACE(OT_DBG_DEBUG, OT_ID_BASE, "MOD[%s] exit OK!\n", tmp->mod_name);
    }
}

/* this function has similar requirement than cmpi_exit_modules.  */
td_s32 cmpi_init_modules(td_void)
{
    umap_module *tmp = TD_NULL;
    umap_module *tmp2 = TD_NULL;

    osal_list_for_each_entry(tmp, &g_mod_list, list) {
        /* control audio somewhere else */
        if (check_mod_is_audio(tmp->mod_id) == TD_TRUE) {
            continue;
        }

        /* already been inited */
        if (tmp->inited) {
            continue;
        }

        if (tmp->pfn_init(tmp->data) < 0) {
            OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "MOD[%s] pfn_init failed!\n", tmp->mod_name);
            goto fail;
        }

        tmp->inited = TD_TRUE;
    }

    cmpi_log_sys_init();
    return 0;
fail:
    /* release modules inited before. */
    tmp2 = tmp;
    osal_list_for_each_entry_reverse(tmp, &tmp2->list, list) {
        if (check_mod_is_audio(tmp->mod_id) == TD_TRUE) {
            continue;
        }

        if (!tmp->inited) {
            continue;
        }

        tmp->pfn_exit();

        tmp->inited = TD_FALSE;
    }

    return -1;
}

/* 只需控制音频相关模块，公共模块由cmpi_exit_modules、cmpi_init_modules进行控制 */
td_s32 cmpi_init_modules_for_audio(td_void)
{
    umap_module *tmp = TD_NULL;
    umap_module *tmp2 = TD_NULL;
    osal_list_for_each_entry(tmp, &g_mod_list, list) {
        /* only for audio */
        if (check_mod_is_audio(tmp->mod_id) == TD_FALSE) {
            continue;
        }

        /* already been inited */
        if (tmp->inited) {
            continue;
        }

        if (tmp->pfn_init(tmp->data) < 0) {
            OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "MOD[%s] pfn_init failed!\n", tmp->mod_name);
            goto fail;
        }
        tmp->inited = TD_TRUE;
    }
    return TD_SUCCESS;

fail:
    /* release modules inited before. */
    tmp2 = tmp;
    osal_list_for_each_entry_reverse(tmp, &tmp2->list, list) {
        /* only for audio */
        if (check_mod_is_audio(tmp->mod_id) == TD_FALSE) {
            continue;
        }

        if (!tmp->inited) {
            continue;
        }

        tmp->pfn_exit();

        tmp->inited = TD_FALSE;
    }

    return TD_FAILURE;
}

td_s32 cmpi_register_module(umap_module *module)
{
    umap_module *tmp = TD_NULL;
    td_s32 ret;

    if (module == TD_NULL ||
        module->pfn_init == TD_NULL ||
        module->pfn_exit == TD_NULL ||
        module->pfn_ver_checker == TD_NULL) {
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "null ptr!\n");
        return -1;
    }

    ot_assert(module->mod_id < MAX_MPP_MODULES);

    /* check if module already registered */
    osal_list_for_each_entry(tmp, &g_mod_list, list) {
        if (tmp->mod_id == module->mod_id) {
            OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "MOD[%s] already registered!\n",
                     module->mod_name);
            return -1;
        }
    }

    /* warn: pfn_init can't get mod_name */
    ret = module->pfn_init(module->data);
    if (ret < 0) {
        OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "MOD[%s] pfn_init failed!\n",
                 module->mod_name);
        return -1;
    }

    module->inited = TD_TRUE;

    osal_list_add_tail(&module->list, &g_mod_list);

    return ret;
}

td_void cmpi_unregister_module(ot_mod_id mod_id)
{
    umap_module *tmp = TD_NULL;
    umap_module *_tmp = TD_NULL;

    ot_assert(mod_id < MAX_MPP_MODULES);

    osal_list_for_each_entry_safe(tmp, _tmp, &g_mod_list, list) {
        if (tmp->mod_id == mod_id) {
            if (tmp->inited) {
                tmp->pfn_exit();
            }

            osal_list_del(&tmp->list);

            OT_TRACE(OT_DBG_DEBUG,
                     OT_ID_BASE, "MOD[%s] unregister OK!\n", tmp->mod_name);
            return;
        }
    }

    OT_TRACE(OT_DBG_ERR, OT_ID_BASE, "MOD[%d] already unregister!\n", mod_id);
}

int comm_init(void)
{
    OSAL_INIT_LIST_HEAD(&g_mod_list);
#ifdef CONFIG_OT_LOG_TRACE_SUPPORT
    if (cmpi_log_init(g_logbuflen) != TD_SUCCESS) {
        OT_PRINT("load base.ko ....fail!\n");
        return TD_FAILURE;
    }
#endif
    OT_PRINT("load base.ko ....OK!\n");
    return TD_SUCCESS;
}

void comm_exit(void)
{
#ifdef CONFIG_OT_LOG_TRACE_SUPPORT
    cmpi_log_exit();
#endif
    OT_PRINT("unload base.ko ....OK!\n");
    return;
}
