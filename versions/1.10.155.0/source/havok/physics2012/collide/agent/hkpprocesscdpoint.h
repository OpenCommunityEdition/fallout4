#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"

struct hkpProcessCdPoint {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpProcessCdPoint);
    hkContactPoint m_contact;
    unsigned int m_contactPointId;
    unsigned int m_padding[3];
};
