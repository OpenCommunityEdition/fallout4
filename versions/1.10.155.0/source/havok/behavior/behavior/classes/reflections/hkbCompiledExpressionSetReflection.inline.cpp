// The inline functions and templates of headers that the original's compiler wrote out for hkbCompiledExpressionSetReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCompiledExpressionSet;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbCompiledExpressionSet::Token>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>::hkEnum();
template hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>::hkEnum();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbCompiledExpressionSet::Token(a0); }
#pragma inline_depth()
