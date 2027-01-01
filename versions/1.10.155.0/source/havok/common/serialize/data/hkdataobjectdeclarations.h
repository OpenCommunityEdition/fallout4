#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

class hkDataClassImpl;
struct hkDataObject_Handle;

struct hkDataClass_MemberInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataClass_MemberInfo);
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char *m_name;
    const hkDataClassImpl *m_owner;
    hkTypeManager::Type *m_type;
    const void *m_valuePtr;
};

struct hkDataObject_Handle {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataObject_Handle);
    unsigned int operator==(const hkDataObject_Handle &h) const { return p0 == h.p0 && p1 == h.p1; }
    unsigned int operator!=(const hkDataObject_Handle &h) const { return p0 != h.p0 || p1 != h.p1; }
    void *p0;
    void *p1;
};
