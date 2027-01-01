#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbEvaluateExpressionModifierInternalState);
    hkbEvaluateExpressionModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_internalExpressionsData(flag) {}
    hkbEvaluateExpressionModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;  // 0x10
};
