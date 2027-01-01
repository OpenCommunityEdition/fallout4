#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaBone;
struct hkInternalClassMember;

class hkaBone {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaBone(hkFinishLoadedObjectFlag other);
    hkaBone(const hkaBone & other);
    hkaBone();
    hkaBone & operator=(const hkaBone & other);
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x0
    hkBool m_lockTranslation;  // 0x8
};
