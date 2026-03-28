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
#include <unistd.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdint.h>
#include <time.h>
#include "securec.h"
#include "ot_osal.h"
#include "osal_inner.h"
#include "osal_ioctl.h"
#include "ot_osal_user.h"

#define OSAL_MAX_DEV_NAME_LEN 48
#define OSAL_MAX_DEV_NUM 1024
#define MEDIA_DYNAMIC_MINOR 128 // max devices
#define PAGE_SHIFT 12
#define DYNAMIC_MINORS 128 /* like dynamic majors */
#define DEV_MINOR_MASK 0xff
#define DEV_COUNT_MASK 0x3ff
#define DEV_COUNT_SHIFT 8
#define BITS_PER_LONG (sizeof(long) * 8)
#define OSAL_US_PER_SECOND 1000000

#define get_file_check_return(file) do {                          \
        if (osal_get_file(file) < 0) \
            return (-1); \
    } while (0)

#define put_file_check_return(file) do {                          \
        if (osal_put_file(file) < 0) \
            return (-1); \
    } while (0)

typedef struct osal_dev_info_ {
    osal_dev *dev;
    unsigned int count;
    struct osal_list_head node;
} osal_dev_info;

struct osal_private_data {
    osal_dev *dev;
    void *data;
    osal_poll table;
    int f_ref_cnt;
};

struct file {
    char name[OSAL_MAX_DEV_NAME_LEN];
    int fd;
    void *private_data;
};

static osal_mutex g_mutex = {
    .mutex = NULL
};
static osal_mutex g_osal_dev_sem = {
    .mutex = NULL
};

static OSAL_LIST_HEAD(g_osal_dev_list);
void **g_osal_minor_map[MEDIA_DYNAMIC_MINOR] = {0};
static unsigned char g_media_minors[DYNAMIC_MINORS / 8]; /* 8: bitmap 1Byte has 8 bit */

void osal_user_device_init(void)
{
    int ret = osal_mutex_init(&g_mutex);
    if (ret != OSAL_SUCCESS) {
        osal_log("ret = %#x\n", ret);
    }
    ret = osal_mutex_init(&g_osal_dev_sem);
    if (ret != OSAL_SUCCESS) {
        osal_log("ret = %#x\n", ret);
    }
}

void osal_user_device_exit(void)
{
    osal_mutex_destroy(&g_mutex);
    osal_mutex_destroy(&g_osal_dev_sem);
}

static int osal_get_file(struct file *file)
{
    struct osal_private_data *pdata = NULL;
    osal_mutex_lock(&g_mutex);
    pdata = file->private_data;
    if (pdata == NULL) {
        osal_mutex_unlock(&g_mutex);
        return OSAL_FAILURE;
    }

    pdata->f_ref_cnt++;
    osal_mutex_unlock(&g_mutex);

    return OSAL_SUCCESS;
}

static int osal_put_file(struct file *file)
{
    struct osal_private_data *pdata = NULL;
    osal_mutex_lock(&g_mutex);
    pdata = file->private_data;
    if (pdata == NULL) {
        osal_mutex_unlock(&g_mutex);
        return OSAL_FAILURE;
    }

    pdata->f_ref_cnt--;
    osal_mutex_unlock(&g_mutex);

    return OSAL_SUCCESS;
}

static int osal_open(struct file *file)
{
    struct osal_private_data *pdata = file->private_data;

    if (pdata != NULL && pdata->dev != NULL && pdata->dev->fops != NULL && pdata->dev->fops->open != NULL) {
        return pdata->dev->fops->open((void *)&(pdata->data));
    }

    return OSAL_SUCCESS;
}

static ssize_t osal_read(struct file *file, char *buf, unsigned long size, long *offset)
{
    struct osal_private_data *pdata = file->private_data;
    int ret = 0;

    get_file_check_return(file);

    if (pdata != NULL && pdata->dev != NULL && pdata->dev->fops != NULL && pdata->dev->fops->read != NULL) {
        ret = pdata->dev->fops->read(buf, (int)size, offset, (void *)&(pdata->data));
    }

    put_file_check_return(file);
    return ret;
}

static ssize_t osal_write(struct file *file, const char *buf, unsigned long size, long *offset)
{
    struct osal_private_data *pdata = file->private_data;
    int ret = -1;

    get_file_check_return(file);
    if (pdata != NULL && pdata->dev != NULL && pdata->dev->fops != NULL && pdata->dev->fops->write != NULL) {
        ret = pdata->dev->fops->write(buf, (int)size, offset, (void *)&(pdata->data));
    }
    put_file_check_return(file);
    return ret;
}

static int osal_release(struct file *file)
{
    int ret = 0;
    struct osal_private_data *pdata = file->private_data;

    get_file_check_return(file);
    if (pdata != NULL && pdata->dev != NULL && pdata->dev->fops != NULL && pdata->dev->fops->release != NULL) {
        ret = pdata->dev->fops->release((void *)&(pdata->data));
    }
    if (ret != 0) {
        put_file_check_return(file);
        osal_log("release failed!\n");
        return ret;
    }

    put_file_check_return(file);
    osal_mutex_lock(&g_mutex);
    if (pdata->f_ref_cnt != 0) {
        osal_log("release failed!\n");
        osal_mutex_unlock(&g_mutex);
        return OSAL_FAILURE;
    }
    free(file->private_data);
    file->private_data = NULL;
    osal_mutex_unlock(&g_mutex);

    return OSAL_SUCCESS;
}

static int osal_ioctl_call_fun(unsigned int cmd, void *ioctl_arg, const osal_fileops *fops, void *private_data)
{
    unsigned int i;
    /* call func; only used inosal_ioctl; no need check cmd, ioctl_arg, fops */
    for (i = 0; i < fops->cmd_cnt; i++) {
        if (fops->cmd_list[i].cmd != cmd || fops->cmd_list[i].handler == NULL) {
            continue;
        }
        return fops->cmd_list[i].handler(cmd, ioctl_arg, private_data);
    }

    return OSAL_FAILURE;
}

static int do_osal_unlocked_ioctl(struct file *file, unsigned int cmd, void *arg)
{
    int ret = OSAL_FAILURE;
    struct osal_private_data *pdata = file->private_data;
    osal_fileops *fops = NULL;

    if (((_IOC_SIZE(cmd) == 0) && (_IOC_DIR(cmd) != _IOC_NONE))) {
        return OSAL_FAILURE;
    }
    if ((pdata == NULL) || (pdata->dev == NULL) || (pdata->dev->fops == NULL)) {
        osal_log("file param err,it is null!\n");
        return OSAL_FAILURE;
    }
    fops = pdata->dev->fops;
    if ((fops->cmd_cnt == 0) || (fops->cmd_list == NULL)) {
        osal_log("fops param err,it is null!\n");
        return OSAL_FAILURE;
    }
    if ((_IOC_DIR(cmd) != _IOC_NONE) && (((char *)(uintptr_t)arg) == NULL)) {
        osal_log("Input param err,it is null!\n");
        return OSAL_FAILURE;
    }
    ret = osal_ioctl_call_fun(cmd, arg, fops, (void *)&(pdata->data));
    if (ret != OSAL_SUCCESS) {
        osal_log("osal_ioctl_call_fun failed! ret=%d!\n", ret);
        return OSAL_FAILURE;
    }
    return ret;
}

static int osal_unlocked_ioctl(struct file *file, unsigned int cmd, void *arg)
{
    int ret;

    get_file_check_return(file);
    ret = do_osal_unlocked_ioctl(file, cmd, arg);
    put_file_check_return(file);

    return ret;
}

static struct file *get_file(int fd)
{
    int count, minor;
    struct file **osal_count_map;

    count = ((unsigned int)fd >> DEV_COUNT_SHIFT) & DEV_COUNT_MASK;
    minor = (unsigned int)fd & DEV_MINOR_MASK;
    if (minor >= MEDIA_DYNAMIC_MINOR) {
        return NULL;
    }

    osal_count_map = (struct file **)g_osal_minor_map[minor];
    if (osal_count_map == NULL) {
        return NULL;
    }

    return osal_count_map[count];
}

static int get_dev_name(char *dst, const char *src, int len)
{
    int cnt = 0;
    char *q = dst;
    char *p = (char *)src;

    if ((dst == NULL) || (src == NULL) || (len <= 0)) {
        return -1;
    }

    while ((cnt < len) && (*p != '\0')) {
        if (*p == '/') {
            q = dst;
            p++;
        } else {
            *q = *p;
            p++;
            q++;
        }
        cnt++;
    }

    *q = '\0';

    return OSAL_SUCCESS;
}

static int find_free_id(const osal_dev *dev)
{
    (void)dev;
    struct file **osal_count_map = (struct file **)g_osal_minor_map[dev->minor];
    unsigned int i;
    unsigned int dev_count = 0;

    if (osal_count_map == NULL) {
        return OSAL_FAILURE;
    }

    for (i = 0; i < OSAL_MAX_DEV_NUM; i++) {
        if (osal_count_map[dev_count] == NULL) {
            break;
        } else {
            dev_count = (dev_count + 1) & DEV_COUNT_MASK;
        }
    }

    if (i >= OSAL_MAX_DEV_NUM) {
        return -1;
    }

    return (int)dev_count;
}

static osal_dev *osal_find_dev(const char *name)
{
    osal_dev_info *c = NULL;
    int dev_find = 0;
    osal_mutex_lock(&g_osal_dev_sem);
    osal_list_for_each_entry(c, &g_osal_dev_list, node)
    {
        if (c->dev == NULL) {
            continue;
        }
        if (!strcmp(c->dev->name, name)) {
            dev_find = 1;
            break;
        }
    }

    if (dev_find == 0) {
        osal_mutex_unlock(&g_osal_dev_sem);
        return NULL;
    }
    osal_mutex_unlock(&g_osal_dev_sem);

    return c->dev;
}

int osal_opendev(const char *path, int flag, ...)
{
    char dev_name[OSAL_MAX_DEV_NAME_LEN] = {};
    struct file **osal_count_map = NULL;
    osal_dev *dev = NULL;
    struct file *file = NULL;
    struct osal_private_data *pdata = NULL;
    int ret, fd;
    int count;

    ret = get_dev_name(dev_name, path, OSAL_MAX_DEV_NAME_LEN);
    if (ret != 0) {
        osal_log("osal_opendev get name fail.\n");
        return OSAL_FAILURE;
    }

    dev = osal_find_dev(dev_name);
    if (dev == NULL) {
        osal_log("osal_opendev not find dev %s.\n", dev_name);
        return OSAL_FAILURE;
    }
    osal_count_map = (struct file **)g_osal_minor_map[dev->minor];
    if (osal_count_map == NULL) {
        return OSAL_FAILURE;
    }

    osal_mutex_lock(&g_osal_dev_sem);
    count = find_free_id(dev);
    if (count < 0 || count >= MEDIA_DYNAMIC_MINOR) {
        osal_mutex_unlock(&g_osal_dev_sem);
        return OSAL_FAILURE;
    }

    file = (struct file *)malloc(sizeof(struct file));
    if (file == NULL) {
        osal_mutex_unlock(&g_osal_dev_sem);
        return OSAL_FAILURE;
    }
    (void)memset_s(file, sizeof(struct file), 0, sizeof(struct file));

    pdata = (struct osal_private_data *)malloc(sizeof(struct osal_private_data));
    if (pdata == NULL) {
        free(file);
        osal_mutex_unlock(&g_osal_dev_sem);
        return OSAL_FAILURE;
    }
    (void)memset_s(pdata, sizeof(struct osal_private_data), 0, sizeof(struct osal_private_data));

    fd = ((unsigned int)count << DEV_COUNT_SHIFT) | (unsigned int)dev->minor;
    pdata->dev = dev;
    file->private_data = pdata;
    file->fd = fd;
    if (memcpy_s(file->name, OSAL_MAX_DEV_NAME_LEN, dev->name, sizeof(dev->name))) {
        free(pdata);
        free(file);
        osal_mutex_unlock(&g_osal_dev_sem);
        return OSAL_FAILURE;
    }
    osal_count_map[count] = file;
    if (osal_open(file) != 0) {
        free(pdata);
        free(file);
        osal_count_map[count]  = NULL;
        osal_mutex_unlock(&g_osal_dev_sem);
        return OSAL_FAILURE;
    }

    osal_mutex_unlock(&g_osal_dev_sem);

    return fd;
}

int osal_closedev(int fd)
{
    struct file *file = NULL;
    struct file **osal_count_map = NULL;
    int count;
    int minor;

    if (fd < 0) {
        return OSAL_FAILURE;
    }

    osal_mutex_lock(&g_osal_dev_sem);
    count = ((unsigned int)fd >> DEV_COUNT_SHIFT) & DEV_COUNT_MASK;
    minor = (unsigned int)fd & DEV_MINOR_MASK;

    if (minor >= MEDIA_DYNAMIC_MINOR) {
        osal_mutex_unlock(&g_osal_dev_sem);
        return OSAL_FAILURE;
    }
    osal_count_map = (struct file **)g_osal_minor_map[minor];
    if (osal_count_map == NULL) {
        osal_mutex_unlock(&g_osal_dev_sem);
        return OSAL_FAILURE;
    }
    if (count >= MEDIA_DYNAMIC_MINOR) {
        osal_mutex_unlock(&g_osal_dev_sem);
        return OSAL_FAILURE;
    }
    file = osal_count_map[count];
    if (file != NULL) {
        if (file->private_data != NULL) {
            osal_release(file);
        }
        free(file);
        osal_count_map[count] = NULL;
    }

    osal_mutex_unlock(&g_osal_dev_sem);
    return OSAL_SUCCESS;
}

int osal_readdev(int fd, void *buf, unsigned long count)
{
    struct file *file = NULL;
    int ret = 0;

    if (fd < 0) {
        return -1;
    }
    file = get_file(fd);
    if (file != NULL) {
        ret = (int)osal_read(file, buf, count, NULL);
    }

    return ret;
}

int osal_writedev(int fd, const void *buf, unsigned long count)
{
    struct file *file = NULL;
    int ret = 0;

    if (fd < 0) {
        return -1;
    }
    file = get_file(fd);
    if (file != NULL) {
        ret = (int)osal_write(file, buf, count, NULL);
    }

    return ret;
}

int osal_ioctldev(int fd, unsigned int cmd, ...)
{
    struct file *file = NULL;
    int ret = 0;
    unsigned long arg = 0;

    if (fd < 0) {
        return -1;
    }

    if (_IOC_DIR(cmd) != _IOC_NONE) {
        va_list arg_ptr;
        va_start(arg_ptr, cmd);
        arg = va_arg(arg_ptr, unsigned long);
        va_end(arg_ptr);
    }

    file = get_file(fd);
    if (file != NULL) {
        ret = osal_unlocked_ioctl(file, cmd, (void *)(uintptr_t)arg);
    }

    return ret;
}

osal_dev *osal_dev_create(const char *name)
{
    osal_dev *dev = NULL;
    int ret;

    if (name == NULL) {
        osal_log("parameter invalid!\n");
        return NULL;
    }
    dev = (osal_dev *)malloc(sizeof(osal_dev));
    if (dev == NULL) {
        osal_log("malloc error!\n");
        return NULL;
    }

    if (memset_s(dev, sizeof(osal_dev), 0, sizeof(osal_dev)) != EOK) {
        free(dev);
        osal_log("memset_s failed!\n");
        return NULL;
    }

    ret = strncpy_s(dev->name, OSAL_DEV_NAME_LEN, name, strlen(name));
    if (ret != EOK) {
        free(dev);
        osal_log("strncpy_s failed!\n");
        return NULL;
    }
    return dev;
}

int osal_dev_destroy(osal_dev *dev)
{
    if (dev == NULL) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    free(dev);
    return OSAL_SUCCESS;
}

static void osal_releasedevice(osal_dev const *pdev)
{
    struct file **osal_count_map = (struct file **)g_osal_minor_map[pdev->minor];
    struct file *file = NULL;
    int i;

    if (osal_count_map == NULL) {
        return;
    }

    for (i = 0; i < OSAL_MAX_DEV_NUM; i++) {
        if (osal_count_map[i] != NULL) {
            file = osal_count_map[i];
            if (file->private_data != NULL) {
                osal_release(file);
            }
            free(file);
            osal_count_map[i] = NULL;
        }
    }

    free(osal_count_map);
    g_osal_minor_map[pdev->minor] = NULL;
    return;
}

static int osal_dev_check_minor(int *dev_minor)
{
    osal_dev_info *ptmp = NULL;

    /* check if registered */
    osal_list_for_each_entry(ptmp, &g_osal_dev_list, node)
    {
        if (ptmp->dev->minor == *dev_minor) {
            return -EBUSY;
        }
    }

    /* check minor */
    if (*dev_minor == 0) {
        int i = DYNAMIC_MINORS;

        while (--i >= 0) {
            if ((g_media_minors[(unsigned int)i >> 3] &   /* 3: left shift 3bit to locate the index of char array */
                (1 << ((unsigned int)i & 7))) == 0) {     /* 7: locate the bit in bitmap */
                break;
            }
        }
        if (i < 0) {
            return -EBUSY;
        }
        *dev_minor = i;
    }
    return OSAL_SUCCESS;
}

int osal_dev_register(osal_dev *dev)
{
    int ret;
    void *osal_count_map = NULL;
    osal_dev_info *dev_node = NULL;

    if ((dev == NULL) || (dev->fops == NULL) || (dev->minor < 0)) {
        osal_log("parameter invalid!\n");
        return OSAL_FAILURE;
    }

    dev_node = (osal_dev_info *)malloc(sizeof(osal_dev_info));
    if (dev_node == NULL) {
        osal_log("malloc error!\n");
        return OSAL_FAILURE;
    }
    if (memset_s(dev_node, sizeof(osal_dev_info), 0, sizeof(osal_dev_info)) != EOK) {
        free(dev_node);
        osal_log("memset_s is failed.\n");
        return OSAL_FAILURE;
    }
    dev_node->dev = dev;
    dev->dev = (void *)dev_node;
    osal_mutex_lock(&g_osal_dev_sem);

    ret = osal_dev_check_minor(&(dev_node->dev->minor));
    if (ret != OSAL_SUCCESS) {
        osal_mutex_unlock(&g_osal_dev_sem);
        free(dev_node);
        return ret;
    }

    if (dev_node->dev->minor < DYNAMIC_MINORS) {
        unsigned int minor = (unsigned int)dev_node->dev->minor;
        g_media_minors[minor >> 3] |= 1 << (minor & 7); /* 3, 7: bitmap write set bit 1 */
    } else {
        osal_mutex_unlock(&g_osal_dev_sem);
        free(dev_node);
        return OSAL_FAILURE;
    }

    /*
     * Add it to the front, so that later devices can "override"
     * earlier defaults
     */
    osal_count_map = (void *)malloc(sizeof(struct file *) * OSAL_MAX_DEV_NUM);
    if (osal_count_map == NULL) {
        /* 3, 7: bitmap write set bit 0 */
        g_media_minors[(unsigned int)dev_node->dev->minor >> 3] &= ~(1 << ((unsigned int)dev_node->dev->minor & 7));
        osal_mutex_unlock(&g_osal_dev_sem);
        free(dev_node);
        return OSAL_FAILURE;
    }
    (void)memset_s(osal_count_map, sizeof(struct file *) * OSAL_MAX_DEV_NUM,
                   0, sizeof(struct file *) * OSAL_MAX_DEV_NUM);
    g_osal_minor_map[dev_node->dev->minor] = osal_count_map;
    osal_list_add(&dev_node->node, &g_osal_dev_list);
    osal_mutex_unlock(&g_osal_dev_sem);

    return OSAL_SUCCESS;
}

void osal_dev_unregister(osal_dev *dev)
{
    osal_dev_info *ptmp = NULL;
    osal_dev_info *_ptmp = NULL;
    osal_dev_info *dev_node = NULL;
    if (dev == NULL) {
        osal_log("parameter invalid!\n");
        return;
    }

    dev_node = (osal_dev_info *)(dev->dev);

    if (osal_list_empty(&dev_node->node)) {
        return;
    }

    osal_mutex_lock(&g_osal_dev_sem);

    osal_list_for_each_entry_safe(ptmp, _ptmp, &g_osal_dev_list, node)
    {
        /* if found, unregister device & driver */
        if (ptmp->dev->minor == dev->minor) {
            unsigned int minor = (unsigned int)dev->minor;
            osal_list_del(&dev_node->node);
            osal_releasedevice(dev);
            g_media_minors[minor >> 3] &= ~(1 << (minor & 7)); /* 3, 7: bitmap write set bit 0 */
            break;
        }
    }
    osal_mutex_unlock(&g_osal_dev_sem);
    return;
}

void osal_poll_wait(osal_poll *table, osal_wait *wait)
{
    osal_unused(table, wait);
    return;
}

void osal_pgprot_noncached(osal_vm *vm)
{
    osal_unused(vm);
    return;
}

void osal_pgprot_cached(osal_vm *vm)
{
    osal_unused(vm);
    return;
}

void osal_pgprot_writecombine(osal_vm *vm)
{
    osal_unused(vm);
    return;
}

int osal_remap_pfn_range(osal_vm *vm, unsigned long addr, unsigned long pfn, unsigned long size)
{
    _osal_unused4(vm, addr, pfn, size);
    return 0;
}

#ifdef CONFIG_USER_SPACE
static inline int osal_fd_copy(long fds_bytes, fd_set *fd_in, unsigned long *fd_out)
{
    if (fd_in) {
        return memcpy_s(fd_out, fds_bytes, fd_in, fds_bytes);
    }
    memset_s(fd_out, fds_bytes, 0, fds_bytes);
    return 0;
}
 
static int osal_do_select(int nfds, unsigned long *read, unsigned long *write, unsigned long *exp, int dev)
{
    long all_bits;
    int i, j;
    unsigned long *inp, *outp, *expp;
    long bit = 1;
    struct file *file = NULL;
    struct osal_private_data *pdata;
    osal_fileops *fops;
    unsigned int mask = 0;
 
    inp = read;
    outp = write;
    expp = exp;
 
    for (i = 0; i < nfds; inp++, outp++, expp++) {
        all_bits = *inp | *outp | *expp;
        if (all_bits == 0) {
            i += (int)BITS_PER_LONG;
            continue;
        }
        for (j = 0; j < (int)BITS_PER_LONG; j++, i++, bit <<= 1) {
            if (i > nfds) {
                break;
            }
            if (!(all_bits & bit)) {
                continue;
            }

            file = get_file(((i << DEV_COUNT_SHIFT) | dev));
            if (file == NULL) {
                osal_printk("get fd : %d file failed.\n", i);
                return OSAL_FAILURE;
            }
            pdata = file->private_data;
 
            fops = pdata->dev->fops;
            if (fops == NULL) {
                osal_printk("get fd : %d file ops is null.\n", i);
                return OSAL_FAILURE;
            }
 
            if (fops->poll == NULL) {
                osal_printk("get fd : %d poll ops is null.\n", i);
                return OSAL_FAILURE;
            }
            mask = fops->poll(NULL, (void *)&(pdata->data));
            if (mask > 0) {
                return mask;
            }
        }
    }
    return 0;
}

void osal_fd_zero(osal_dev_fd_set *set)
{
    FD_ZERO(&(set->fds));
    set->dev = -1;
}

void osal_fd_set(int fd, osal_dev_fd_set *set)
{
    int real_fd, dev;

    real_fd = ((unsigned int)fd >> DEV_COUNT_SHIFT) & DEV_COUNT_MASK;
    dev = (unsigned int)fd & DEV_MINOR_MASK;

    if (set->dev != -1 && set->dev != dev) {
        osal_printk("ERR: fd set need same module: need-[%d], now-[%d]\n", set->dev, dev);
        return;
    }

    FD_SET(real_fd, &(set->fds));
    set->dev = dev;
}

void osal_fd_clr(int fd, osal_dev_fd_set *set)
{
    int real_fd, dev;

    real_fd = ((unsigned int)fd >> DEV_COUNT_SHIFT) & DEV_COUNT_MASK;
    dev = (unsigned int)fd & DEV_MINOR_MASK;

    if (set->dev != -1 && set->dev != dev) {
        osal_printk("ERR: fd clr need same module: need-[%d], now-[%d]\n", set->dev, dev);
        return;
    }

    FD_CLR(real_fd, &(set->fds));
}

int osal_fd_isset(int fd, osal_dev_fd_set *set)
{
    int real_fd = ((unsigned int)fd >> DEV_COUNT_SHIFT) & DEV_COUNT_MASK;
    return FD_ISSET(real_fd, &(set->fds));
}

static int validate_parameters(int nfds, struct timeval *timeout)
{
    if (nfds <= 0 || timeout == NULL) {
        return OSAL_FAILURE;
    }
    if (timeout->tv_sec < 0 || timeout->tv_usec < 0) {
        return OSAL_FAILURE;
    }
    return OSAL_SUCCESS;
}

static long long calculate_time(struct timeval *timeout)
{
    long long time = timeout->tv_sec * OSAL_US_PER_SECOND + timeout->tv_usec;
    if (time <= 0) {
        osal_printk("time param invalid\n");
        return 0;
    }
    return time;
}

static int copy_and_initialize_fd_sets(long fds_bytes, osal_dev_fd_set *readfds, osal_dev_fd_set *writefds,
    osal_dev_fd_set *exceptfds, unsigned long *read_fd, unsigned long *write_fd, unsigned long *exp_fd,
    unsigned long *res_read, unsigned long *res_write, unsigned long *res_exp)
{
    if (osal_fd_copy(fds_bytes, &(readfds->fds), read_fd) || osal_fd_copy(fds_bytes, &(writefds->fds), write_fd) ||
        osal_fd_copy(fds_bytes, &(exceptfds->fds), exp_fd)) {
        return OSAL_FAILURE;
    }
    (void)memset_s(res_read, fds_bytes, 0, fds_bytes);
    (void)memset_s(res_write, fds_bytes, 0, fds_bytes);
    (void)memset_s(res_exp, fds_bytes, 0, fds_bytes);
    return 0;
}

static int perform_select_loop(int nfds, unsigned long *read_fd, unsigned long *write_fd, unsigned long *exp_fd,
    int dev, long long time, struct timeval *timeout)
{
    int ret;
    struct timespec start_tp, end_tp;
    long tv_sec, tv_usec;

    (void)clock_gettime(CLOCK_MONOTONIC, &start_tp);
    do {
        ret = osal_do_select(nfds, read_fd, write_fd, exp_fd, dev);
        if (ret < 0) {
            ret = OSAL_FAILURE;
            break;
        } else if (ret > 0) {
            break;
        } else {
            (void)clock_gettime(CLOCK_MONOTONIC, &end_tp);
            tv_sec = end_tp.tv_sec - start_tp.tv_sec;
            tv_usec = (end_tp.tv_nsec - start_tp.tv_nsec) / 1000; /* 1000:coefficient */
            if ((tv_sec * OSAL_US_PER_SECOND + tv_usec) >= time) {
                timeout->tv_sec = 0;
                timeout->tv_usec = 0;
                break;
            }
            timeout->tv_sec = tv_sec > 0 ? tv_sec : 0;
            timeout->tv_usec = tv_usec > 0 ? tv_usec : 0;
        }
        (void)usleep(10 * 1000); /* 10 * 1000 : sleep microseconds */
    } while (1);
    return ret;
}

int osal_select(int nfds, osal_dev_fd_set *readfds, osal_dev_fd_set *writefds, osal_dev_fd_set *exceptfds,
    struct timeval *timeout)
{
    int ret, dev, real_nfds;
    long fds_bytes;
    unsigned long *bits;
    unsigned long stack_fds[8192];
    unsigned long *read_fd, *write_fd, *exp_fd, *res_read, *res_write, *res_exp;
    long long time;

    ret = validate_parameters(nfds, timeout);
    if (ret != 0) {
        return ret;
    }

    time = calculate_time(timeout);
    if (time == 0) {
        return OSAL_FAILURE;
    }

    dev = readfds->dev;
    real_nfds = (((unsigned int)nfds >> DEV_COUNT_SHIFT) & DEV_COUNT_MASK) + 1;
    fds_bytes = (long)(real_nfds + ((BITS_PER_LONG - 1)) / BITS_PER_LONG);

    bits = stack_fds;
    if (fds_bytes > (long)(sizeof(stack_fds) / 6)) { /* 6:fd for six parts */
        bits = (unsigned long *)malloc(fds_bytes * 6); /* 6:fd for six parts */
        if (!bits) {
            return OSAL_FAILURE;
        }
    }

    read_fd = bits;
    write_fd = bits + fds_bytes;
    exp_fd = bits + 2 * fds_bytes; /* 2:exp_fd addr index */
    res_read = bits + 3 * fds_bytes; /* 3:res_read addr index */
    res_write = bits + 4 * fds_bytes; /* 4:res_write addr index */
    res_exp = bits + 5 * fds_bytes; /* 5:res_exp addr index */

    ret = copy_and_initialize_fd_sets(fds_bytes, readfds, writefds, exceptfds, read_fd, write_fd, exp_fd,
        res_read, res_write, res_exp);
    if (ret != 0) {
        goto out;
    }

    ret = perform_select_loop(nfds, read_fd, write_fd, exp_fd, dev, time, timeout);

out:
    if (bits != stack_fds) {
        free(bits);
    }
    return ret;
}
#endif
