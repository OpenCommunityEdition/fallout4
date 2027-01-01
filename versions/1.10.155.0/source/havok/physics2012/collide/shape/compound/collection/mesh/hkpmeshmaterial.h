#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
struct hkInternalClassMember;

class hkpMeshMaterial {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMeshMaterial);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
    unsigned int m_filterInfo;
};
