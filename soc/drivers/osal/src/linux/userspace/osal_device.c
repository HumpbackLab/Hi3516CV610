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
    osal_pmops *pmops;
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

    return osal_ioctl_call_fun(cmd, arg, fops, (void *)&(pdata->data));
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
    dev_node->pmops = dev->pmops;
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
 
static int osal_select_poll_one(int i, int dev, unsigned int *mask)
{
    struct osal_private_data *pdata;
    struct file *file;

    file = get_file(((i << DEV_COUNT_SHIFT) | dev));
    if (file == NULL) {
        return OSAL_FAILURE;
    }
    pdata = file->private_data;
    if (pdata == NULL || pdata->dev->fops == NULL || pdata->dev->fops->poll == NULL) {
        return OSAL_FAILURE;
    }
    *mask = pdata->dev->fops->poll(NULL, (void *)&(pdata->data));
    return OSAL_SUCCESS;
}

static int osal_select_writeback(int i, unsigned int mask, unsigned long *inp,
    unsigned long *outp, unsigned long *expp, long bit, unsigned long *res_read,
    unsigned long *res_write, unsigned long *res_exp)
{
    int cnt = 0;

    if ((mask & (OSAL_POLLIN | OSAL_POLLPRI | OSAL_POLLRDNORM | OSAL_POLLRDBAND)) && (*inp & bit)) {
        res_read[i / BITS_PER_LONG] |= (1UL << (i % BITS_PER_LONG));
        cnt++;
    }
    if ((mask & (OSAL_POLLOUT | OSAL_POLLWRNORM)) && (*outp & bit)) {
        res_write[i / BITS_PER_LONG] |= (1UL << (i % BITS_PER_LONG));
        cnt++;
    }
    if ((mask & (OSAL_POLLERR | OSAL_POLLHUP | OSAL_POLLNVAL)) && (*expp & bit)) {
        res_exp[i / BITS_PER_LONG] |= (1UL << (i % BITS_PER_LONG));
        cnt++;
    }
    return cnt;
}

static int osal_select_scan_word(int nfds, long all_bits, unsigned long *inp,
    unsigned long *outp, unsigned long *expp, int dev, unsigned long *res_read,
    unsigned long *res_write, unsigned long *res_exp, int *pi)
{
    int i = *pi, ready = 0;
    int j;
    long bit;

    for (j = 0, bit = 1; j < (int)BITS_PER_LONG; j++, i++, bit <<= 1) {
        unsigned int mask;

        if (i >= nfds) {
            break;
        }
        if (!(all_bits & bit)) {
            continue;
        }
        if (osal_select_poll_one(i, dev, &mask) != OSAL_SUCCESS) {
            return OSAL_FAILURE;
        }
        if (mask == 0) {
            continue;
        }
        ready += osal_select_writeback(i, mask, inp, outp, expp, bit,
            res_read, res_write, res_exp);
    }
    *pi = i;
    return ready;
}

int osal_select(int nfds, unsigned long *read, unsigned long *write, unsigned long *exp,
    unsigned long *res_read, unsigned long *res_write, unsigned long *res_exp, int dev)
{
    int i, ready_cnt = 0;
    unsigned long *inp = read;
    unsigned long *outp = write;
    unsigned long *expp = exp;

    if (res_read == NULL || res_write == NULL || res_exp == NULL) {
        return OSAL_FAILURE;
    }

    for (i = 0; i < nfds; inp++, outp++, expp++) {
        long all_bits = *inp | *outp | *expp;
        if (all_bits == 0) {
            i += (int)BITS_PER_LONG;
            continue;
        }
        int ret = osal_select_scan_word(nfds, all_bits, inp, outp, expp, dev,
            res_read, res_write, res_exp, &i);
        if (ret < 0) {
            return OSAL_FAILURE;
        }
        ready_cnt += ret;
    }
    return ready_cnt;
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

#endif

void osal_pm_media_suspend(void)
{
    osal_dev_info *dev_node = NULL;

    osal_mutex_lock(&g_osal_dev_sem);
    osal_list_for_each_entry(dev_node, &g_osal_dev_list, node) {
        if ((dev_node->dev != NULL) && (dev_node->pmops != NULL) &&
            (dev_node->pmops->pm_suspend != NULL)) {
            if (dev_node->pmops->private_data != NULL) {
                dev_node->pmops->pm_suspend(dev_node->pmops->private_data);
            } else {
                dev_node->pmops->pm_suspend(NULL);
            }
        }
    }
    osal_mutex_unlock(&g_osal_dev_sem);
}

void osal_pm_media_resume(void)
{
    osal_dev_info *dev_node = NULL;

    osal_mutex_lock(&g_osal_dev_sem);
    osal_list_for_each_entry_reverse(dev_node, &g_osal_dev_list, node) {
        if ((dev_node->dev != NULL) && (dev_node->pmops != NULL) &&
            (dev_node->pmops->pm_resume != NULL)) {
            if (dev_node->pmops->private_data != NULL) {
                dev_node->pmops->pm_resume(dev_node->pmops->private_data);
            } else {
                dev_node->pmops->pm_resume(NULL);
            }
        }
    }
    osal_mutex_unlock(&g_osal_dev_sem);
}

void osal_pm_lowpower_enter(void)
{
    osal_dev_info *dev_node = NULL;

    osal_mutex_lock(&g_osal_dev_sem);
    osal_list_for_each_entry(dev_node, &g_osal_dev_list, node) {
        if ((dev_node->dev != NULL) && (dev_node->pmops != NULL) &&
            (dev_node->pmops->pm_lowpower_enter != NULL)) {
            if (dev_node->pmops->private_data != NULL) {
                dev_node->pmops->pm_lowpower_enter(dev_node->pmops->private_data);
            } else {
                dev_node->pmops->pm_lowpower_enter(NULL);
            }
        }
    }
    osal_mutex_unlock(&g_osal_dev_sem);
}

void osal_pm_lowpower_exit(void)
{
    osal_dev_info *dev_node = NULL;

    osal_mutex_lock(&g_osal_dev_sem);
    osal_list_for_each_entry_reverse(dev_node, &g_osal_dev_list, node) {
        if ((dev_node->dev != NULL) && (dev_node->pmops != NULL) &&
            (dev_node->pmops->pm_lowpower_exit != NULL)) {
            if (dev_node->pmops->private_data != NULL) {
                dev_node->pmops->pm_lowpower_exit(dev_node->pmops->private_data);
            } else {
                dev_node->pmops->pm_lowpower_exit(NULL);
            }
        }
    }
    osal_mutex_unlock(&g_osal_dev_sem);
}
