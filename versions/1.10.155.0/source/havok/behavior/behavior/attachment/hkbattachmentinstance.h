#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/behavior/behavior/attachment/hkbattachmenttargets.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkReferencedObject;
class hkbAttachmentSetup;

struct hkbAttachmentInstance {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbAttachmentInstance);
    hkbAttachmentSetup * m_setup;  // 0x0
    hkbAttachmentTargets m_targets;  // 0x8
    float m_timeAttached;  // 0x68
    hkRefPtr<hkReferencedObject> m_constraint;  // 0x70
};
