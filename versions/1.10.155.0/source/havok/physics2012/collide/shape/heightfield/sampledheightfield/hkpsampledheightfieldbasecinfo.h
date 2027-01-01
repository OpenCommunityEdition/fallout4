#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpSampledHeightFieldBaseCinfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSampledHeightFieldBaseCinfo);
    hkpSampledHeightFieldBaseCinfo();
    hkVector4f m_scale;
    int m_xRes;
    int m_zRes;
    float m_minHeight;
    float m_maxHeight;
    hkBool m_useProjectionBasedHeight;
};
