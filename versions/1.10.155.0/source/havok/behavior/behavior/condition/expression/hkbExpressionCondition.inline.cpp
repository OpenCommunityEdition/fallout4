// The inline functions and templates of headers that the original's compiler wrote out for hkbExpressionCondition.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCondition;
class __declspec(dllexport) hkbCompiledExpressionSet;
class __declspec(dllexport) hkbExpressionCondition;

#include "havok/behavior/behavior/condition/expression/hkbexpressioncondition.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkRefPtr<hkbCompiledExpressionSet>::hkRefPtr();
template hkRefPtr<hkbCompiledExpressionSet>::~hkRefPtr();
template struct EmitConversion<hkRefPtr<hkbCompiledExpressionSet>, hkbCompiledExpressionSet *>;
template hkbCompiledExpressionSet * hkRefPtr<hkbCompiledExpressionSet>::operator->() const;
template void hkRefPtr<hkbCompiledExpressionSet>::setAndDontIncrementRefCount(hkbCompiledExpressionSet *);
template hkbCompiledExpressionSet * hkRefPtr<hkbCompiledExpressionSet>::val() const;
