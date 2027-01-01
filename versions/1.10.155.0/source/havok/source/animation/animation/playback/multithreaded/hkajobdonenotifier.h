#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkSemaphore;

struct hkaJobDoneNotifier {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkaJobDoneNotifier);
    hkaJobDoneNotifier();
    void signal();
    hkSemaphore * m_semaphore;  // 0x0
    unsigned int * m_flag;  // 0x8
};
