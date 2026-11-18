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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include "sample_comm.h"
#include "sdk_module_init.h"
#include "osal_uds.h"

static volatile sig_atomic_t g_server_running = 1;

static void signal_handler(int signo)
{
    if (signo == SIGINT || signo == SIGTERM) {
        g_server_running = 0;
        printf("[SDK Server] Received signal %d, preparing to exit...\n", signo);
    }
}

static int server_signal_init(void)
{
    struct sigaction sa;
    
    (void)memset_s(&sa, sizeof(sa), 0, sizeof(sa));
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    
    if (sigaction(SIGINT, &sa, NULL) < 0) {
        perror("sigaction SIGINT");
        return -1;
    }
    
    if (sigaction(SIGTERM, &sa, NULL) < 0) {
        perror("sigaction SIGTERM");
        return -1;
    }
    
    return 0;
}

td_s32 main(td_s32 argc, td_char *argv[])
{
    int ret;
    
    (void)argc;
    (void)argv;
    
    printf("========================================\n");
    printf("  SDK Server Starting...\n");
    printf("========================================\n");

    ret = server_signal_init();
    if (ret != 0) {
        printf("[Server] server_signal_init failed\n");
        return -1;
    }
    
    ret = sdk_init();
    if (ret != 0) {
        printf("[Server] sdk_init failed, ret=%d\n", ret);
        return -1;
    }

    ret = osal_uds_server_start();
    if (ret != 0) {
        printf("[Server] uds server failed, ret=%d\n", ret);
        goto exit;
    }
    
    printf("[SDK Server] initialized successfully, entering main loop...\n");
    
    /* Main loop - wait for signal to exit */
    while (g_server_running) {
        sleep(1);
    }

    printf("[SDK Server] Main loop exited, cleaning up...\n");
    osal_uds_server_stop();
exit:
    sdk_exit();
    
    printf("========================================\n");
    printf("  SDK Server Exited\n");
    printf("========================================\n");
    
    return ret;
}
