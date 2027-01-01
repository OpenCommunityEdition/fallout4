#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkTransformd;
class hkTransformf;
struct hkInternalClassMember;

class hkFloat16Transform {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkFloat16Transform);
    static const hkClass &staticClass();
    HK_DECLARE_POD_TYPE();
    void _getTransform(hkTransformd &) const;
    void _getTransform(hkTransformf &) const;
    void getTransform(hkTransformd &) const;
    void getTransform(hkTransformf &) const;
    static const hkInternalClassMember Members[];
protected:
    hkFloat16 m_elements[12];
};
