#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaBone;
struct hkInternalClassMember;

class hkaBone {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkaBone);
    static const hkClass & staticClass();
    hkaBone(hkFinishLoadedObjectFlag flag) : m_name(flag) {}
    hkaBone(const hkaBone & other);
    hkaBone() : m_lockTranslation(false) {}
    hkaBone & operator=(const hkaBone & other);
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x0
    hkBool m_lockTranslation;  // 0x8
};
