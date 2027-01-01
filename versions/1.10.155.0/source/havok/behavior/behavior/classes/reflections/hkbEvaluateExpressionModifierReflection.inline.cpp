// The inline functions and templates of headers that the original's compiler wrote out for hkbEvaluateExpressionModifierReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbExpressionData;
class __declspec(dllexport) hkbExpressionDataArray;
class __declspec(dllexport) hkbEvaluateExpressionModifier;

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
template hkEnum<hkbExpressionData::ExpressionEventMode, signed char>::hkEnum<hkbExpressionData::ExpressionEventMode, signed char>();
template hkArray<hkbExpressionData, hkContainerHeapAllocator>::~hkArray<hkbExpressionData, hkContainerHeapAllocator>();
template hkArrayBase<hkbExpressionData>::~hkArrayBase<hkbExpressionData>();
template void hkArrayBase<hkbExpressionData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbExpressionData>::clear();
template void hkArray<hkbExpressionData, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbExpressionData>::getCapacity() const;
