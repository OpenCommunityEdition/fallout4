#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkStringObject : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkStringObject);
    static const hkClass &staticClass();
    hkStringObject(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_string(flag) {}
    hkStringObject(const char *);
    static const hkInternalClassMember Members[];
    hkStringPtr m_string;
};
