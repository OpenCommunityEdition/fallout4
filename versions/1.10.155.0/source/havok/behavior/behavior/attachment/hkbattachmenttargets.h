#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"

struct hkbAttachmentTargets {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbAttachmentTargets);
    hkbAttachmentTargets();
    hkbHandle m_attacherHandle;  // 0x0
    hkbHandle m_attacheeHandle;  // 0x30
};
