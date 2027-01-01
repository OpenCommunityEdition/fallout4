// The inline functions and templates of headers that the original's compiler wrote out for hkbEvaluateExpressionModifierInternalState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEvaluateExpressionModifierInternalState;

#include "havok/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifierinternalstate.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithArray<hkbEvaluateExpressionModifier::InternalExpressionData>(hkbEvaluateExpressionModifier::InternalExpressionData *, int, hkbEvaluateExpressionModifier::InternalExpressionData const *, hkTrait::TraitBool<0>);
template hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator> & hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::operator=(hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator> const &);
template void hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::copy(hkbEvaluateExpressionModifier::InternalExpressionData *, hkbEvaluateExpressionModifier::InternalExpressionData const *, int);
template hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData> & hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::getSize() const;
