#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

class hkbEventInfo {
public:
    enum Flags {
        FLAG_SILENT = 1,
        FLAG_SYNC_POINT,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbEventInfo();
    bool isSyncPoint();
    bool isSilent();
    static const hkInternalClassMember Members[0];
    hkFlags<hkbEventInfo::Flags, unsigned int> m_flags;  // 0x0
};
