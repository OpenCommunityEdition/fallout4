#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkpBroadPhaseHandle {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBroadPhaseHandle);
    hkpBroadPhaseHandle(hkFinishLoadedObjectFlag) {}
    hkpBroadPhaseHandle() : m_id(0) {}
    static const hkInternalClassMember Members[];
    unsigned int m_id;
};
