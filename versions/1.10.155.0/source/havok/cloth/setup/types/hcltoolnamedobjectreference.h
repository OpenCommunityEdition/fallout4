#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hclToolNamedObjectReference {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclToolNamedObjectReference);
    static const hkClass &staticClass();
    hclToolNamedObjectReference(hkFinishLoadedObjectFlag flag) : m_pluginName(flag), m_objectName(flag) {}
    hclToolNamedObjectReference(const char *, const char *);
    hclToolNamedObjectReference();
    void reHash();
    bool operator==(const hclToolNamedObjectReference &) const;
    void setNull();
    bool isNull() const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_pluginName;
    hkStringPtr m_objectName;
    unsigned int m_hash;
};
