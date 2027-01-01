#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefvariant.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
struct hkInternalClassMember;

struct hkxAttribute {
    enum Hint {
        HINT_NONE,
        HINT_IGNORE,
        HINT_TRANSFORM,
        HINT_SCALE = 4,
        HINT_TRANSFORM_AND_SCALE = 6,
        HINT_FLIP = 8,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkxAttribute);
    static const hkClass &staticClass();
    hkxAttribute(hkFinishLoadedObjectFlag);
    hkxAttribute();
    void setValue(hkReferencedObject *, const hkClass *);
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefVariant m_value;
};
