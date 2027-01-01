#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
struct hkInternalClassMember;

class hkbScriptCondition : public hkbCondition {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbScriptCondition);
    static const hkClass & staticClass();
    hkbScriptCondition(hkFinishLoadedObjectFlag flag) : hkbCondition(flag), m_conditionScript(flag) {}
    hkbScriptCondition();
    virtual bool isTrue(const hkbContext &) const;
    virtual bool requiresLua() const { return true; }
    static const hkInternalClassMember Members[0];
    hkStringPtr m_conditionScript;  // 0x10
};
