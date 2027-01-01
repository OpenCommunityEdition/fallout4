// The inline functions and templates of headers that the original's compiler wrote out for hkbExpressionCondition.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCondition;
class __declspec(dllexport) hkbCompiledExpressionSet;
class __declspec(dllexport) hkbExpressionCondition;

#include "havok/behavior/behavior/condition/expression/hkbexpressioncondition.h"
#include "havok/source/behavior/behavior/condition/hkbcondition.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkRefPtr<hkbCompiledExpressionSet>::hkRefPtr<hkbCompiledExpressionSet>();
template hkRefPtr<hkbCompiledExpressionSet>::~hkRefPtr<hkbCompiledExpressionSet>();
template hkbCompiledExpressionSet * hkRefPtr<hkbCompiledExpressionSet>::operator->() const;
template void hkRefPtr<hkbCompiledExpressionSet>::setAndDontIncrementRefCount(hkbCompiledExpressionSet *);
template hkbCompiledExpressionSet * hkRefPtr<hkbCompiledExpressionSet>::val() const;
