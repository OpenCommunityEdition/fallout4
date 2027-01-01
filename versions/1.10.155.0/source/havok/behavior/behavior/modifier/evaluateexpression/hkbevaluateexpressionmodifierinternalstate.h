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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbEvaluateExpressionModifierInternalState(hkFinishLoadedObjectFlag);
    hkbEvaluateExpressionModifierInternalState();
    static const hkInternalClassMember Members[0];
    hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;  // 0x10
};
