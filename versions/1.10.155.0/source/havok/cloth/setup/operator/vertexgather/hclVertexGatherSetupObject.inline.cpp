// The inline functions and templates of headers that the original's compiler wrote out for hclVertexGatherSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclGatherAllVerticesOperator;
class __declspec(dllexport) hclGatherSomeVerticesOperator;

#include "havok/cloth/cloth/operator/vertexgather/hclgatherallverticesoperator.h"
#include "havok/cloth/cloth/operator/vertexgather/hclgathersomeverticesoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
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

template hkArray<int, hkContainerHeapAllocator> * hkMemoryAllocator::_bufAlloc<hkArray<int, hkContainerHeapAllocator>>(int &);
template hkArray<hkBool, hkContainerHeapAllocator> * hkMemoryAllocator::_bufAlloc<hkArray<hkBool, hkContainerHeapAllocator>>(int &);
template void hkArrayUtil::construct<hkArray<hkBool, hkContainerHeapAllocator>>(hkArray<hkBool, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclGatherSomeVerticesOperator::VertexPair>(hclGatherSomeVerticesOperator::VertexPair *, int, hclGatherSomeVerticesOperator::VertexPair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkBool, hkContainerHeapAllocator>>(hkArray<hkBool, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hclGatherSomeVerticesOperator::VertexPair const * hkAddByteOffsetConst<hclGatherSomeVerticesOperator::VertexPair>(hclGatherSomeVerticesOperator::VertexPair const *, __int64);
template hkArray<int, hkContainerHeapAllocator> const * hkAddByteOffsetConst<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> const *, __int64);
template hkArray<hkArray<hkBool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray(int);
template hkArrayBase<hkArray<hkBool, hkContainerHeapAllocator>>::hkArrayBase();


template hkArray<hkArray<hkBool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkArray<hkBool, hkContainerHeapAllocator>>::~hkArrayBase();
template void hkArrayBase<hkBool>::operator delete(void *, unsigned __int64);
template hkArray<hkBool, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkBool, hkContainerHeapAllocator>>::operator[](int);



template void hkArrayBase<hkArray<hkBool, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclGatherSomeVerticesOperator::VertexPair>::_pushBack(hkMemoryAllocator &, hclGatherSomeVerticesOperator::VertexPair const &);


template void hkArrayBase<hkArray<hkBool, hkContainerHeapAllocator>>::clear();
template void hkArray<hkArray<hkBool, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkArray<hkBool, hkContainerHeapAllocator>>::getCapacity() const;
template void hkArray<hclGatherSomeVerticesOperator::VertexPair, hkContainerHeapAllocator>::pushBack(hclGatherSomeVerticesOperator::VertexPair const &);

