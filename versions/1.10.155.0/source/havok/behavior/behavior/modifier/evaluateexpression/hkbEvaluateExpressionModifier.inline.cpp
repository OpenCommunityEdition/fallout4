// The inline functions and templates of headers that the original's compiler wrote out for hkbEvaluateExpressionModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbExpressionDataArray;
class __declspec(dllexport) hkbEvaluateExpressionModifier;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/evaluateexpression/hkbevaluateexpressionmodifier.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

signed char (*phkMath_clamp_signed_char_signed_char_signed_char)(signed char, signed char, signed char) = &hkMath::clamp<signed char, signed char, signed char>;
short (*phkMath_clamp_short_short_short)(short, short, short) = &hkMath::clamp<short, short, short>;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template void hkArrayUtil::construct<hkbEvaluateExpressionModifier::InternalExpressionData>(hkbEvaluateExpressionModifier::InternalExpressionData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkbExpressionData>(hkbExpressionData *, int, hkbExpressionData const *, hkTrait::TraitBool<0>);
template hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbExpressionData, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::hkArrayBase();
template hkArrayBase<hkbExpressionData>::hkArrayBase();
template hkRefPtr<hkbCompiledExpressionSet>::hkRefPtr(hkRefPtr<hkbCompiledExpressionSet> const &);
template hkRefPtr<hkbExpressionDataArray>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbExpressionDataArray>::hkRefPtr();
template hkRefPtr<hkbExpressionDataArray>::~hkRefPtr();
template hkArray<hkbExpressionData, hkContainerHeapAllocator> & hkArray<hkbExpressionData, hkContainerHeapAllocator>::operator=(hkArray<hkbExpressionData, hkContainerHeapAllocator> const &);
template hkBool hkEnum<hkbExpressionData::ExpressionEventMode, signed char>::operator==(hkbExpressionData::ExpressionEventMode) const;
template hkbEvaluateExpressionModifier::InternalExpressionData & hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::operator[](int);
template hkbEvaluateExpressionModifier::InternalExpressionData const & hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::operator[](int) const;
template hkbExpressionData & hkArrayBase<hkbExpressionData>::operator[](int);
template struct EmitConversion<hkRefPtr<hkbExpressionDataArray>, hkbExpressionDataArray *>;
template hkbExpressionDataArray * hkRefPtr<hkbExpressionDataArray>::operator->() const;
template hkResult hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbExpressionData>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbEvaluateExpressionModifier::InternalExpressionData>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkbExpressionData>::copy(hkbExpressionData *, hkbExpressionData const *, int);
template hkArrayBase<hkbExpressionData> & hkArrayBase<hkbExpressionData>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbExpressionData> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbExpressionData>::getSize() const;
template void hkRefPtr<hkbExpressionDataArray>::setAndDontIncrementRefCount(hkbExpressionDataArray *);
template void hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator>::setSize(int);
template hkbExpressionDataArray * hkRefPtr<hkbExpressionDataArray>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkbEvaluateExpressionModifier::InternalExpressionData(); }
#pragma inline_depth()
