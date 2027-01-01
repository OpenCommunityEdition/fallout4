// The inline functions and templates of headers that the original's compiler wrote out for hkbEvaluateExpressionModifierInternalStateReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEvaluateExpressionModifierInternalState;

#include "havok/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifierinternalstate.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkbEvaluateExpressionModifier::InternalExpressionData>(hkbEvaluateExpressionModifier::InternalExpressionData *, int, hkTrait::TraitBool<0>);
template hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::~hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>();
template hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::~hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>();
template void hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::clear();
template void hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::getCapacity() const;
