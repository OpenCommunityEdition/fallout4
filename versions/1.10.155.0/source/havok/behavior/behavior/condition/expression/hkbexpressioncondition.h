#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbCompiledExpressionSet;
class hkbContext;
struct hkInternalClassMember;

class hkbExpressionCondition : public hkbCondition {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbExpressionCondition);
    static const hkClass & staticClass();
    hkbExpressionCondition(hkFinishLoadedObjectFlag flag) : hkbCondition(flag), m_expression(flag), m_compiledExpressionSet(flag) {}
    hkbExpressionCondition() {}
    virtual ~hkbExpressionCondition();
    virtual bool isTrue(const hkbContext &) const;
    void compile(const hkbContext &);
    hkbCompiledExpressionSet * getCompiledExpressionSet();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_expression;  // 0x10
private:
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;  // 0x18
};
