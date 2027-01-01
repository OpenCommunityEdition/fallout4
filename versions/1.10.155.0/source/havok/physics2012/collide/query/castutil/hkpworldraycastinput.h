#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkpWorldRayCastInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWorldRayCastInput);
    hkpWorldRayCastInput();
    hkVector4f m_from;
    hkVector4f m_to;
    hkBool m_enableShapeCollectionFilter;
    unsigned int m_filterInfo;
    unsigned __int64 m_userData;
};
