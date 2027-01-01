#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbCompiledExpressionSet;
class hkbContext;
struct hkInternalClassMember;

class hkbExpressionCondition : public hkbCondition {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbExpressionCondition(hkFinishLoadedObjectFlag);
    hkbExpressionCondition();
    virtual ~hkbExpressionCondition();
    virtual bool isTrue(const hkbContext &) const;
    void compile(const hkbContext &);
    hkbCompiledExpressionSet * getCompiledExpressionSet();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_expression;  // 0x10
private:
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;  // 0x18
};
