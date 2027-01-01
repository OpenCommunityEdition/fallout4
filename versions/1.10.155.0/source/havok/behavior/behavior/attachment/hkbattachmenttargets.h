#pragma once
#include "havok/source/behavior/behavior/utils/hkbhandle.h"

struct hkbAttachmentTargets {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbAttachmentTargets();
    hkbHandle m_attacherHandle;  // 0x0
    hkbHandle m_attacheeHandle;  // 0x30
};
