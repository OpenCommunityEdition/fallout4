#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
struct hkInternalClassMember;

class hkbStringCondition : public hkbCondition {
public:
    typedef bool EvaluationFunction(const char *);
    HK_DECLARE_CLASS_ALLOCATOR(hkbStringCondition);
    static const hkClass & staticClass();
    hkbStringCondition(hkFinishLoadedObjectFlag flag) : hkbCondition(flag), m_conditionString(flag) {}
    hkbStringCondition();
    virtual bool isTrue(const hkbContext &) const;
    static const hkInternalClassMember Members[0];
    static bool (*m_evaluationFunction)(const char *);
    static bool m_defaultReturnValue;
    hkStringPtr m_conditionString;  // 0x10
};
