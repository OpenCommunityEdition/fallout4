// The inline functions and templates of headers that the original's compiler wrote out for hkbCompiledExpressionSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCompiledExpressionSet;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
float (*phkMath_sqrtInverse)(const float) = &hkMath::sqrtInverse;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadFloor)(const __m128 &) = &hkMath::quadFloor;
float (*phkMath_floor)(const float) = &hkMath::floor;
float (*phkMath_ceil)(const float) = &hkMath::ceil;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
float (*phkMath_asin)(const float) = &hkMath::asin;
float (*phkMath_pow)(const float, const float) = &hkMath::pow;
float (*phkMath_atan2)(const float, const float) = &hkMath::atan2;
template void hkArrayUtil::construct<hkbCompiledExpressionSet::Token>(hkbCompiledExpressionSet::Token *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbCompiledExpressionSet::Token>(hkbCompiledExpressionSet::Token *, int, hkbCompiledExpressionSet::Token const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbCompiledExpressionSet::Token>(hkbCompiledExpressionSet::Token *, int, hkTrait::TraitBool<0>);
template hkbCompiledExpressionSet::Token const * hkAddByteOffsetConst<hkbCompiledExpressionSet::Token>(hkbCompiledExpressionSet::Token const *, __int64);
template void hkAlgorithm::swap<float>(float &, float &);
template hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbCompiledExpressionSet::Token>::hkArrayBase();
template hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>::hkEnum(hkbCompiledExpressionSet::Token::Operator);
template hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>::hkEnum(hkbCompiledExpressionSet::Token::TokenType);
template hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbCompiledExpressionSet::Token>::~hkArrayBase();
template void hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>::operator=(hkbCompiledExpressionSet::Token::Operator);
template void hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>::operator=(hkbCompiledExpressionSet::Token::TokenType);
template hkBool hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>::operator==(hkbCompiledExpressionSet::Token::Operator) const;
template hkBool hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>::operator==(hkbCompiledExpressionSet::Token::TokenType) const;
template hkBool hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>::operator!=(hkbCompiledExpressionSet::Token::Operator) const;
template hkBool hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>::operator!=(hkbCompiledExpressionSet::Token::TokenType) const;
template hkbCompiledExpressionSet::Token & hkArrayBase<hkbCompiledExpressionSet::Token>::operator[](int);
template hkbCompiledExpressionSet::Token const & hkArrayBase<hkbCompiledExpressionSet::Token>::operator[](int) const;
template hkbVariableInfo const & hkArrayBase<hkbVariableInfo>::operator[](int) const;
template struct EmitConversion<hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>, hkbCompiledExpressionSet::Token::Operator>;
template struct EmitConversion<hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>, hkbCompiledExpressionSet::Token::TokenType>;
template void hkArrayBase<hkbCompiledExpressionSet::Token>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbCompiledExpressionSet::Token>::_pushBack(hkMemoryAllocator &, hkbCompiledExpressionSet::Token const &);
template void hkArrayBase<bool>::_pushBack(hkMemoryAllocator &, bool const &);
template hkResult hkArrayBase<hkbCompiledExpressionSet::Token>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbCompiledExpressionSet::Token>::_setSize(hkMemoryAllocator &, int);
template float & hkArrayBase<float>::back();
template hkbCompiledExpressionSet::Token & hkArrayBase<hkbCompiledExpressionSet::Token>::back();
template bool & hkArrayBase<bool>::back();
template void hkArrayBase<hkbCompiledExpressionSet::Token>::clear();
template void hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbCompiledExpressionSet::Token>::getCapacity() const;
template int hkArrayBase<hkbCompiledExpressionSet::Token>::getSize() const;
template void hkArrayBase<float>::popBack(int);
template void hkArrayBase<hkbCompiledExpressionSet::Token>::popBack(int);
template void hkArrayBase<bool>::popBack(int);
template void hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>::pushBack(hkbCompiledExpressionSet::Token const &);
template void hkArray<bool, hkContainerHeapAllocator>::pushBack(bool const &);
template void hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>::setSize(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkbCompiledExpressionSet::Token(); }
#pragma inline_depth()
