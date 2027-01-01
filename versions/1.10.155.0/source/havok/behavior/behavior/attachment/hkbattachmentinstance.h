#pragma once
#include "havok/behavior/behavior/attachment/hkbattachmenttargets.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkReferencedObject;
class hkbAttachmentSetup;

struct hkbAttachmentInstance {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbAttachmentSetup * m_setup;  // 0x0
    hkbAttachmentTargets m_targets;  // 0x8
    float m_timeAttached;  // 0x68
    hkRefPtr<hkReferencedObject> m_constraint;  // 0x70
};
