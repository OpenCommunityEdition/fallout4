#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxAttribute(hkFinishLoadedObjectFlag);
    hkxAttribute();
    void setValue(hkReferencedObject *, const hkClass *);
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x0
    hkRefVariant m_value;  // 0x8
};
