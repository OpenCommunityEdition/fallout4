// The inline functions and templates of headers that the original's compiler wrote out for hknpHybridAabbTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"

template void hkArrayUtil::construct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const **, int, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair *, int, hkTrait::TraitBool<0>);
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerHeapAllocator>::hkArray(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const **, int, int);
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>::hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node, hkContainerHeapAllocator>::hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node, hkContainerHeapAllocator>();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::hkArray(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair *, int, int);
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::hkArrayBase(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair *, int, int);
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalArray<hkAabb16>::hkLocalArray(int);
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::~hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::~hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::~hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::~hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>();
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, 128, hkContainerHeapAllocator>::~hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, 128, hkContainerHeapAllocator>();
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, 128, hkContainerHeapAllocator>::~hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, 128, hkContainerHeapAllocator>();
template hkLocalArray<hkAabb16>::~hkLocalArray<hkAabb16>();
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator new(unsigned __int64, void *);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::operator new(unsigned __int64, void *);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator new(unsigned __int64);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator new(unsigned __int64, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator delete(void *, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::operator delete(void *, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::operator delete(void *, unsigned __int64);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator delete(void *, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator delete(void *, unsigned __int64);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair & hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::operator[](int);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator new[](unsigned __int64, void *);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator new[](unsigned __int64, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator delete[](void *, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator delete[](void *, void *);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::_pushBack(hkMemoryAllocator &, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *const &);
template hkResult hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::_reserve(hkMemoryAllocator &, int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *& hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::back();
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::clear();
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::clear();
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::clear();
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::getCapacity() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::getCapacity() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::getSize() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::getSize() const;
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::popBack(int);
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerHeapAllocator>::pushBack(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *const &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::pushBackUnchecked(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *const &);
template hkBool hkLocalArray<hkAabb16>::wasReallocated() const;

#ifdef BETAVERSION
template void hkArrayUtil::construct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::swap<int>(int &, int &);
template hkResult hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template int const * hkArrayBase<int>::begin() const;
template void hkArrayBase<int>::pushBackUnchecked(int const &);
template hkResult hkArray<int, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
#endif
