#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

class hkbEventInfo {
public:
    enum Flags {
        FLAG_SILENT = 1,
        FLAG_SYNC_POINT,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbEventInfo);
    static const hkClass & staticClass();
    hkbEventInfo() : m_flags(static_cast<hkbEventInfo::Flags>(0)) {}
    bool isSyncPoint() { return ((m_flags.get() >> 1) & 1) != 0; }
    bool isSilent() { return (m_flags.get() & 1) != 0; }
    static const hkInternalClassMember Members[0];
    hkFlags<hkbEventInfo::Flags, unsigned int> m_flags;  // 0x0
};
