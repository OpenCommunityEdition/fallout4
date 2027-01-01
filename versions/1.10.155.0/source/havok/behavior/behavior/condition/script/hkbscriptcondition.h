#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
struct hkInternalClassMember;

class hkbScriptCondition : public hkbCondition {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbScriptCondition(hkFinishLoadedObjectFlag);
    hkbScriptCondition();
    virtual bool isTrue(const hkbContext &) const;
    virtual bool requiresLua() const;
    static const hkInternalClassMember Members[0];
    hkStringPtr m_conditionScript;  // 0x10
};
