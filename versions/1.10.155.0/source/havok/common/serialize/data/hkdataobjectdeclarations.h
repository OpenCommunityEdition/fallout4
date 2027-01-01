#pragma once
#include "havok/common/serialize/typemanager/hktypemanager.h"

class hkDataClassImpl;
struct hkDataObject_Handle;

struct hkDataClass_MemberInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDataClass_MemberInfo();
    const char * m_name;  // 0x0
    const hkDataClassImpl * m_owner;  // 0x8
    hkTypeManager::Type * m_type;  // 0x10
    const void * m_valuePtr;  // 0x18
};

struct hkDataObject_Handle {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    unsigned int operator==(const hkDataObject_Handle &) const;
    unsigned int operator!=(const hkDataObject_Handle &) const;
    void * p0;  // 0x0
    void * p1;  // 0x8
};
