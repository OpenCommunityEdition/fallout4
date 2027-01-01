#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
struct hkInternalClassMember;

class hkbCondition : public hkReferencedObject {
public:
    virtual bool isTrue(const hkbContext &) const = 0;
    virtual bool requiresLua() const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCondition(hkFinishLoadedObjectFlag);
    hkbCondition();
    static const hkInternalClassMember Members[0];
};
