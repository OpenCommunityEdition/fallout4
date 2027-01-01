// The inline functions and templates of headers that the original's compiler wrote out for hkbCompiledExpressionSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCompiledExpressionSet;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/utils/hkbcompiledexpressionset.h"
#include "havok/source/behavior/behavior/variables/hkbvariableinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::construct<hkbCompiledExpressionSet::Token>(hkbCompiledExpressionSet::Token *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkbCompiledExpressionSet::Token>(hkbCompiledExpressionSet::Token *, int, hkbCompiledExpressionSet::Token const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbCompiledExpressionSet::Token>(hkbCompiledExpressionSet::Token *, int, hkTrait::TraitBool<0>);
template hkbCompiledExpressionSet::Token const * hkAddByteOffsetConst<hkbCompiledExpressionSet::Token>(hkbCompiledExpressionSet::Token const *, __int64);
template void hkAlgorithm::swap<float>(float &, float &);
template hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>::hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>();
template hkArrayBase<hkbCompiledExpressionSet::Token>::hkArrayBase<hkbCompiledExpressionSet::Token>();
template hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>::hkEnum(hkbCompiledExpressionSet::Token::Operator);
template hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>::hkEnum(hkbCompiledExpressionSet::Token::TokenType);
template hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>::~hkArray<hkbCompiledExpressionSet::Token, hkContainerHeapAllocator>();
template hkArrayBase<hkbCompiledExpressionSet::Token>::~hkArrayBase<hkbCompiledExpressionSet::Token>();
template void hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>::operator=(hkbCompiledExpressionSet::Token::Operator);
template void hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>::operator=(hkbCompiledExpressionSet::Token::TokenType);
template hkBool hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>::operator==(hkbCompiledExpressionSet::Token::Operator) const;
template hkBool hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>::operator==(hkbCompiledExpressionSet::Token::TokenType) const;
template hkBool hkEnum<hkbCompiledExpressionSet::Token::Operator, signed char>::operator!=(hkbCompiledExpressionSet::Token::Operator) const;
template hkBool hkEnum<hkbCompiledExpressionSet::Token::TokenType, signed char>::operator!=(hkbCompiledExpressionSet::Token::TokenType) const;
template hkbCompiledExpressionSet::Token & hkArrayBase<hkbCompiledExpressionSet::Token>::operator[](int);
template hkbCompiledExpressionSet::Token const & hkArrayBase<hkbCompiledExpressionSet::Token>::operator[](int) const;
template hkbVariableInfo const & hkArrayBase<hkbVariableInfo>::operator[](int) const;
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
