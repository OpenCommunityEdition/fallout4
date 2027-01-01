#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
struct hkInternalClassMember;

class hkbCondition : public hkReferencedObject {
public:
    virtual bool isTrue(const hkbContext &) const = 0;
    virtual bool requiresLua() const { return false; }
    HK_DECLARE_CLASS_ALLOCATOR(hkbCondition);
    static const hkClass & staticClass();
    hkbCondition(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbCondition() {}
    static const hkInternalClassMember Members[0];
};
