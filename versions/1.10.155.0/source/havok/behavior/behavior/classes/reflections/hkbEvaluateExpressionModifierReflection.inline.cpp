// The inline functions and templates of headers that the original's compiler wrote out for hkbEvaluateExpressionModifierReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbExpressionData;
class __declspec(dllexport) hkbExpressionDataArray;
class __declspec(dllexport) hkbEvaluateExpressionModifier;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hkbExpressionData>(hkbExpressionData *, int, hkTrait::TraitBool<0>);
template hkArray<hkbExpressionData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbExpressionData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkbExpressionData::ExpressionEventMode, signed char>::hkEnum();
template hkArray<hkbExpressionData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbExpressionData>::~hkArrayBase();
template void hkArrayBase<hkbExpressionData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbExpressionData>::clear();
template void hkArray<hkbExpressionData, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbExpressionData>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbEvaluateExpressionModifier::InternalExpressionData(a0); }
#pragma inline_depth()
