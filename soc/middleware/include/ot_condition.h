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

#ifndef CONDITION_H
#define CONDITION_H

#include <stdint.h>
#include <sys/types.h>
#include <time.h>
#include <pthread.h>
#include "ot_mutex.h"

namespace Common {

constexpr long int SEC_TO_NSEC = 1000000000ULL;

class OtCondition {
public:
    enum class WakeUpType {
        WAKE_UP_ONE = 0,
        WAKE_UP_ALL = 1
    };

    OtCondition();
    virtual ~OtCondition();
    int32_t Wait(OtMutex& mutex);
    int32_t WaitRelative(OtMutex& mutex, long reltime);
    void Signal();
    void Signal(WakeUpType type)
    {
        if (type == WakeUpType::WAKE_UP_ONE) {
            Signal();
        } else {
            Broadcast();
        }
    }
    void Broadcast();

private:
    pthread_cond_t mCond;
};

inline OtCondition::OtCondition()
{
    (void)pthread_cond_init(&mCond, NULL);
}

inline OtCondition::~OtCondition()
{
    (void)pthread_cond_destroy(&mCond);
}

inline int32_t OtCondition::Wait(OtMutex& mutex)
{
    return -pthread_cond_wait(&mCond, &mutex.mMutex);
}

inline int32_t OtCondition::WaitRelative(OtMutex& mutex, long reltime)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += reltime / SEC_TO_NSEC;
    ts.tv_nsec += reltime % SEC_TO_NSEC;
    if (ts.tv_nsec >= SEC_TO_NSEC) {
        ts.tv_nsec -= SEC_TO_NSEC;
        ts.tv_sec  += 1;
    }
    return -pthread_cond_timedwait(&mCond, &mutex.mMutex, &ts);
}

inline void OtCondition::Signal()
{
    (void)pthread_cond_signal(&mCond);
}

inline void OtCondition::Broadcast()
{
    (void)pthread_cond_broadcast(&mCond);
}

} // namespace Common

#endif // CONDITION_H
