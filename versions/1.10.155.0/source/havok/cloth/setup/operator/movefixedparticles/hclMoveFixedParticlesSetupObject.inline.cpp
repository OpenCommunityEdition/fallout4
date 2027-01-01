// The inline functions and templates of headers that the original's compiler wrote out for hclMoveFixedParticlesSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclMoveParticlesOperator;

#include "havok/cloth/cloth/operator/moveparticles/hclmoveparticlesoperator.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator> * hkMemoryAllocator::_bufAlloc<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>>(int &);
template void hkArrayUtil::construct<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>>(hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclMoveParticlesOperator::VertexParticlePair>(hclMoveParticlesOperator::VertexParticlePair *, int, hclMoveParticlesOperator::VertexParticlePair const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclMoveParticlesOperator::VertexParticlePair>(hclMoveParticlesOperator::VertexParticlePair *, int, hclMoveParticlesOperator::VertexParticlePair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>>(hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hclMoveParticlesOperator::VertexParticlePair const * hkAddByteOffsetConst<hclMoveParticlesOperator::VertexParticlePair>(hclMoveParticlesOperator::VertexParticlePair const *, __int64);
template void hkAlgorithm::quickSort<hclMoveParticlesOperator::VertexParticlePair, bool (*)(hclMoveParticlesOperator::VertexParticlePair const &, hclMoveParticlesOperator::VertexParticlePair const &)>(hclMoveParticlesOperator::VertexParticlePair *, int, bool (*)(hclMoveParticlesOperator::VertexParticlePair const &, hclMoveParticlesOperator::VertexParticlePair const &));
template void hkAlgorithm::quickSortRecursive<hclMoveParticlesOperator::VertexParticlePair, bool (*)(hclMoveParticlesOperator::VertexParticlePair const &, hclMoveParticlesOperator::VertexParticlePair const &)>(hclMoveParticlesOperator::VertexParticlePair *, int, int, bool (*)(hclMoveParticlesOperator::VertexParticlePair const &, hclMoveParticlesOperator::VertexParticlePair const &));
template hkArray<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray(int);
template hkArrayBase<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>>::hkArrayBase();


template hkArray<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>>::~hkArrayBase();
template void hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::operator delete(void *, unsigned __int64);
template hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator> & hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>::operator=(hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator> const &);
template hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator> & hkArrayBase<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>>::operator[](int);

template void hkArrayBase<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::_pushBack(hkMemoryAllocator &, hclMoveParticlesOperator::VertexParticlePair const &);
template hkResult hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::_reserve(hkMemoryAllocator &, int);

template hclMoveParticlesOperator::VertexParticlePair * hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::begin();
template void hkArrayBase<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>>::clear();
template void hkArray<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::copy(hclMoveParticlesOperator::VertexParticlePair *, hclMoveParticlesOperator::VertexParticlePair const *, int);
template hkArrayBase<hclMoveParticlesOperator::VertexParticlePair> & hkArrayBase<hclMoveParticlesOperator::VertexParticlePair>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclMoveParticlesOperator::VertexParticlePair> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>>::getCapacity() const;
template void hkArray<hclMoveParticlesOperator::VertexParticlePair, hkContainerHeapAllocator>::pushBack(hclMoveParticlesOperator::VertexParticlePair const &);

