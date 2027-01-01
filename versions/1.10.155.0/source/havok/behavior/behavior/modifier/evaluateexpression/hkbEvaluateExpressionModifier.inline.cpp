// The inline functions and templates of headers that the original's compiler wrote out for hkbEvaluateExpressionModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbExpressionDataArray;
class __declspec(dllexport) hkbEvaluateExpressionModifier;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::construct<hkbEvaluateExpressionModifier::InternalExpressionData>(hkbEvaluateExpressionModifier::InternalExpressionData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkbExpressionData>(hkbExpressionData *, int, hkbExpressionData const *, hkTrait::TraitBool<0>);
template hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>();
template hkArray<hkbExpressionData, hkContainerHeapAllocator>::hkArray<hkbExpressionData, hkContainerHeapAllocator>();
template hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>();
template hkArrayBase<hkbExpressionData>::hkArrayBase<hkbExpressionData>();
template hkRefPtr<hkbCompiledExpressionSet>::hkRefPtr(hkRefPtr<hkbCompiledExpressionSet> const &);
template hkRefPtr<hkbExpressionDataArray>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbExpressionDataArray>::hkRefPtr<hkbExpressionDataArray>();
template hkRefPtr<hkbExpressionDataArray>::~hkRefPtr<hkbExpressionDataArray>();
template hkBool hkEnum<hkbExpressionData::ExpressionEventMode, signed char>::operator==(hkbExpressionData::ExpressionEventMode) const;
template hkbEvaluateExpressionModifier::InternalExpressionData & hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::operator[](int);
template hkbEvaluateExpressionModifier::InternalExpressionData const & hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::operator[](int) const;
template hkbExpressionData & hkArrayBase<hkbExpressionData>::operator[](int);
template hkbExpressionDataArray * hkRefPtr<hkbExpressionDataArray>::operator->() const;
template hkResult hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbExpressionData>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkbExpressionData>::copy(hkbExpressionData *, hkbExpressionData const *, int);
template int hkArrayBase<hkbExpressionData>::getSize() const;
template void hkRefPtr<hkbExpressionDataArray>::setAndDontIncrementRefCount(hkbExpressionDataArray *);
template void hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::setSize(int);
template hkbExpressionDataArray * hkRefPtr<hkbExpressionDataArray>::val() const;
