#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

class hkCustomAttributes {
public:
    struct Attribute {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Attribute);
        static const hkInternalClassMember Members[];
        const char *m_name;
        hkVariant m_value;
    };
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkCustomAttributes);
    const hkVariant *getAttribute(const char *) const;
    static const hkInternalClassMember Members[];
private:
    const Attribute *m_attributes;
    int m_numAttributes;
};
