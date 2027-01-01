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
    hkaBone(const hkaBone & other) {
        if (this != &other) {
            m_name = other.m_name;
            m_lockTranslation = other.m_lockTranslation;
        }
    }
    hkaBone() : m_lockTranslation(false) {}
    hkaBone & operator=(const hkaBone & other) {
        if (this != &other) {
            m_name = other.m_name;
            m_lockTranslation = other.m_lockTranslation;
        }
        return *this;
    }
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x0
    hkBool m_lockTranslation;  // 0x8
};
