#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/serialize/typemanager/hktypemanager.h"

class hkDataClassImpl;
struct hkDataObject_Handle;

struct hkDataClass_MemberInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataClass_MemberInfo);
    hkDataClass_MemberInfo();
    const char *m_name;
    const hkDataClassImpl *m_owner;
    hkTypeManager::Type *m_type;
    const void *m_valuePtr;
};

struct hkDataObject_Handle {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataObject_Handle);
    unsigned int operator==(const hkDataObject_Handle &) const;
    unsigned int operator!=(const hkDataObject_Handle &) const;
    void *p0;
    void *p1;
};
