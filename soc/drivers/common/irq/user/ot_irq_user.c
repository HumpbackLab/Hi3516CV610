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

#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <string.h>
#include <pthread.h>
#include <sys/prctl.h>
#include <sched.h>
#include <stdbool.h>
#include <sys/mman.h>

#include "mkp_irq.h"
#include "securec.h"
#include "ot_osal.h"
#include "ot_irq_user.h"

#define IRQ_THREAD_NAME_LEN 32

typedef struct {
    int dev_fd;
    unsigned int irq_num;
    bool run_flag;
    bool in_interrupt_flag;
    osal_irq_handler handler;
    pthread_t thread;
    td_irq_arg *dev;
} irq_handler_attr;

typedef struct irq_hdl {
    irq_handler_attr hdl_attr;
    struct irq_hdl *next;
} irq_handler_t;

static irq_handler_t *irq_hdl_head = NULL;
static int g_irq_fd = -1;
static int g_irq_mmapdev_fd = -1;
static pthread_mutex_t g_irq_fd_mutex = PTHREAD_MUTEX_INITIALIZER;

static int irq_check_open(void)
{
    (void)pthread_mutex_lock(&g_irq_fd_mutex);
    if (g_irq_fd < 0) {
        g_irq_fd = open("/dev/" OT_IRQ_DEVICE_NAME, O_RDWR);
        if (g_irq_fd < 0) {
            (void)pthread_mutex_unlock(&g_irq_fd_mutex);
            perror("open irq fail !");
            return OSAL_FAILURE;
        }
    }
    (void)pthread_mutex_unlock(&g_irq_fd_mutex);
    return OSAL_SUCCESS;
}

#define irq_open_file_return()      \
    do {                            \
        int ret_;                \
        ret_ = irq_check_open();    \
        if (ret_ != OSAL_SUCCESS) {   \
            return ret_;            \
        }                           \
    } while (0)

#define irq_open_file_return_ptr()      \
    do {                            \
        int ret_;                \
        ret_ = irq_check_open();    \
        if (ret_ != OSAL_SUCCESS) {   \
            return NULL;            \
        }                           \
    } while (0)

static int irq_mmapdev_check_open(void)
{
    (void)pthread_mutex_lock(&g_irq_fd_mutex);
    if (g_irq_mmapdev_fd < 0) {
        g_irq_mmapdev_fd = open("/dev/" OT_IRQ_MMAPDEVNAME, O_RDWR);
        if (g_irq_mmapdev_fd < 0) {
            (void)pthread_mutex_unlock(&g_irq_fd_mutex);
            perror("open irq_mmadev fail !");
            return OSAL_FAILURE;
        }
    }
    (void)pthread_mutex_unlock(&g_irq_fd_mutex);
    return OSAL_SUCCESS;
}

#define irq_mmapdev_open_file_return_ptr()      \
    do {                            \
        int ret_;                \
        ret_ = irq_mmapdev_check_open();    \
        if (ret_ != OSAL_SUCCESS) {   \
            return NULL;            \
        }                           \
    } while (0)

static irq_handler_t *add_list(irq_handler_attr *irqattr)
{
    irq_handler_t *tmp;
    tmp = (irq_handler_t *)malloc(sizeof(irq_handler_t));
    if (tmp == NULL) {
        return NULL;
    }

    (void)memset_s(tmp, sizeof(irq_handler_t), 0, sizeof(irq_handler_t));
    memcpy_s(&tmp->hdl_attr, sizeof(irq_handler_attr), irqattr, sizeof(irq_handler_attr));
    tmp->next = irq_hdl_head;
    irq_hdl_head = tmp;
    return tmp;
}

static irq_handler_t *get_list_node(unsigned int irq, td_irq_arg *dev)
{
    irq_handler_t *tmp = irq_hdl_head;
    while (tmp != NULL) {
        if (tmp->hdl_attr.irq_num == irq && tmp->hdl_attr.dev == dev) {
            return tmp;
        }
        tmp = tmp->next;
    }
    return NULL;
}

static int del_list_node(unsigned int irq, td_irq_arg *dev)
{
    irq_handler_t *tmp = irq_hdl_head;
    irq_handler_t *pre = irq_hdl_head;
    while (tmp != NULL) {
        if (tmp->hdl_attr.irq_num == irq && tmp->hdl_attr.dev == dev) {
            if (tmp == pre) { // del head
                irq_hdl_head = tmp->next;
            } else {
                pre->next = tmp->next;
            }
            free(tmp);

            return 0;
        }
        pre = tmp;
        tmp = tmp->next;
    }
    return -1;
}

void *irq_handl_routine(void *arg)
{
    int ret;
    td_irq_attr irqdev = { 0 };
    char pt_name[IRQ_THREAD_NAME_LEN] = {0};
    irq_handler_t *hdl = (irq_handler_t *)arg;
    irq_handler_attr *hdl_attr = &hdl->hdl_attr;

    irq_open_file_return_ptr();
    irqdev.irq_num = hdl_attr->irq_num;
    irqdev.dev = hdl_attr->dev;
    (void)sprintf_s(pt_name, IRQ_THREAD_NAME_LEN - 1, "ot_user_irq_%d", irqdev.irq_num);
    prctl(PR_SET_NAME, pt_name, 0, 0, 0);
    while (hdl_attr->run_flag) {
        ret = ioctl(g_irq_fd, IRQ_WAIT_IRQ_CTRL, &irqdev);
        if (ret == 0) {
            if (hdl_attr->handler != NULL) {
                hdl_attr->in_interrupt_flag = 1;
                hdl_attr->handler(hdl_attr->irq_num, irqdev.dev);
                hdl_attr->in_interrupt_flag = 0;
            }
        } else if (ret == OT_ERR_IRQ_UNEXIST) {
            osal_printk("OT_ERR_IRQ_UNEXIST\n");
            return NULL;
        } else {
            osal_printk(".%d.", hdl_attr->irq_num);
        }
    }
    osal_printk("irq thread exit,%p\n", hdl_attr->handler);
    return NULL;
}

int ot_irq_request_irq(unsigned int irq, osal_irq_handler handler, osal_irq_handler thread_fn,
    const char *name, td_irq_arg *dev)
{
    td_irq_attr irqdev;
    irq_handler_t *irq_hdl = NULL;
    irq_handler_attr hdl_attr;
    int ret;
    pthread_attr_t attr;
    struct sched_param param;

    irq_open_file_return();
    if (get_list_node(irq, dev) != NULL) {
        osal_printk("ERROR:irq already request:%d,%p\n", irq, dev);
        return -1;
    }

    pthread_attr_init(&attr);
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    param.sched_priority = sched_get_priority_max(SCHED_FIFO);
    pthread_attr_setschedparam(&attr, &param);

    hdl_attr.dev_fd = g_irq_fd;
    hdl_attr.handler = handler;
    hdl_attr.irq_num = irq;
    hdl_attr.dev = dev;
    hdl_attr.run_flag = 1;

    irqdev.irq_num = irq;
    irqdev.irq_mod = IRQ_TRIG_AS_CNT;

    irqdev.enable_flag = 1;
    irqdev.dev = dev;
    irqdev.wait_mode = IRQ_WAIT_FOREVER;
    (void)strncpy_s(irqdev.irq_name, MAX_IRQ_NAME_LEN, name, MAX_IRQ_NAME_LEN - 1);

    ret = ioctl(g_irq_fd, IRQ_REQUEST_OR_FREE_IRQ_CTRL, &irqdev); // requst irq
    if (ret != 0) {
        osal_printk("IRQ_REQUEST_OR_FREE_IRQ_CTRL failed:%d,irq_num:%d\n", ret, irqdev.irq_num);
        return -1;
    }

    irq_hdl = add_list(&hdl_attr);
    if (irq_hdl == NULL) {
        osal_printk("alloc irq_hdl failed!\n");
        return -1;
    }

    ret = pthread_create(&(irq_hdl->hdl_attr.thread), &attr, irq_handl_routine, irq_hdl);
    if (ret != 0) {
        osal_printk("create pthread1 failed:%d\n", ret);
        (void)del_list_node(irq, dev);
        return -1;
    }
    pthread_attr_destroy(&attr);

    return 0;
}

void ot_irq_free_irq(unsigned int irq, td_irq_arg *dev)
{
    td_irq_attr irqdev;
    irq_handler_t *hdl;

    hdl = get_list_node(irq, dev);
    if (hdl == NULL) {
        osal_printk("do not get irq:%d,%p\n", irq, dev);
        return;
    }
    irqdev.irq_num = irq;
    irqdev.enable_flag = 0;
    irqdev.dev = dev;
    ioctl(g_irq_fd, IRQ_REQUEST_OR_FREE_IRQ_CTRL, &irqdev); // free irq

    hdl->hdl_attr.run_flag = 0;
    pthread_join(hdl->hdl_attr.thread, NULL);
    del_list_node(irq, dev);
}

int ot_irq_in_interrupt(void)
{
    irq_handler_t *tmp = irq_hdl_head;

    while (tmp != NULL) {
        if (tmp->hdl_attr.in_interrupt_flag) {
            return 1;
        }
        tmp = tmp->next;
    }
    return 0;
}

// do not use this function
int ot_irq_platform_get_irq(td_irq_arg *dev, unsigned int num)
{
    td_irq_attr irqdev = {0};

    irq_open_file_return();
    irqdev.irq_num = num;
    irqdev.dev = dev;
    return ioctl(g_irq_fd, IRQ_IOC_GET_IRQ_NUM_CTRL, &irqdev);
}

int ot_irq_platform_set_irq_reg(unsigned int irq_num, td_int_reg_info *reg_info)
{
    td_irq_set_reg_info info = {0};

    irq_open_file_return();
    if (reg_info == NULL) {
        osal_printk("osal_irq_set_irq_reg ERROR: invalid para\n");
        return -1;
    }
    info.irq_num = irq_num;
    (void)memcpy_s(&info.reg_info, sizeof(td_int_reg_info), reg_info, sizeof(td_int_reg_info));
    return ioctl(g_irq_fd, IRQ_IOC_SET_IRQ_REG_CTRL, &info);
}

int ot_irq_platform_get_irq_byname(td_irq_arg *dev, const char *name)
{
    td_irq_attr irqdev = {0};

    irq_open_file_return();
    irqdev.dev = dev;
    (void)strncpy_s(irqdev.irq_name, MAX_IRQ_NAME_LEN, name, MAX_IRQ_NAME_LEN - 1);
    return ioctl(g_irq_fd, IRQ_IOC_GET_IRQ_NUM_CTRL, &irqdev);
}

void *ot_irq_mmapdev(void *addr, unsigned long length, int prot, int flags, int fd, unsigned long offset)
{
    irq_mmapdev_open_file_return_ptr();
    #ifdef CONFIG_CROSS_ANDROID
    return mmap64(addr, length, prot, flags, g_irq_mmapdev_fd, offset);
    #else
    return mmap(addr, length, prot, flags, g_irq_mmapdev_fd, offset);
    #endif
}

