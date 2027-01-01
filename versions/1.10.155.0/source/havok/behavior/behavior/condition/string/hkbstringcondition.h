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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbStringCondition(hkFinishLoadedObjectFlag);
    hkbStringCondition();
    virtual bool isTrue(const hkbContext &) const;
    static const hkInternalClassMember Members[0];
    static bool (*m_evaluationFunction)(const char *);
    static bool m_defaultReturnValue;
    hkStringPtr m_conditionString;  // 0x10
};
