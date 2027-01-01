// The inline functions and templates of headers that the original's compiler wrote out for hknpHybridAabbTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkAabb16;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridaabbtree.local.h"
#include "havok/physics/internal/collide/broadphase/hybrid/hknphybridbroadphaseutils.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/common/base/algorithm/sort/hksort.h"

void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
unsigned short (*phkMath_max2_unsigned_short_unsigned_int)(unsigned short, unsigned int) = &hkMath::max2<unsigned short, unsigned int>;
unsigned short (*phkMath_min2_unsigned_short_unsigned_int)(unsigned short, unsigned int) = &hkMath::min2<unsigned short, unsigned int>;
unsigned short (*phkMath_max2_unsigned_short_unsigned_short)(unsigned short, unsigned short) = &hkMath::max2<unsigned short, unsigned short>;
unsigned short (*phkMath_min2_unsigned_short_unsigned_short)(unsigned short, unsigned short) = &hkMath::min2<unsigned short, unsigned short>;
template void hkArrayUtil::construct<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>(OptimizeStruct<unsigned int, unsigned int, hkAabb16> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const **, int, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>(OptimizeStruct<unsigned int, unsigned int, hkAabb16> *, int, OptimizeStruct<unsigned int, unsigned int, hkAabb16> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>(OptimizeStruct<unsigned int, unsigned int, hkAabb16> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair *, int, hkTrait::TraitBool<0>);
template OptimizeStruct<unsigned int, unsigned int, hkAabb16> const * hkAddByteOffsetConst<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>(OptimizeStruct<unsigned int, unsigned int, hkAabb16> const *, __int64);
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerHeapAllocator>::hkArray(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const **, int, int);
template hkArray<OptimizeStruct<unsigned int, unsigned int, hkAabb16>, hkContainerHeapAllocator>::hkArray(OptimizeStruct<unsigned int, unsigned int, hkAabb16> *, int, int);
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::hkArray(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair *, int, int);
template hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::hkArrayBase(OptimizeStruct<unsigned int, unsigned int, hkAabb16> *, int, int);
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::hkArrayBase();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::hkArrayBase();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::hkArrayBase(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair *, int, int);
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArrayAligned16<OptimizeStruct<unsigned int, unsigned int, hkAabb16>, 64, hkContainerHeapAllocator>::hkInplaceArrayAligned16(int);
template hkLocalArray<hkAabb16>::hkLocalArray(int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair::KeyPair(unsigned int, unsigned int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair::KeyPair();
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::NodeManager();
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::PtrPair(void *, void *);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::PtrPair();
template hkArray<OptimizeStruct<unsigned int, unsigned int, hkAabb16>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::~hkArrayBase();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::~hkArrayBase();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::~hkArrayBase();
template hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::~hkArrayBase();
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArrayAligned16<OptimizeStruct<unsigned int, unsigned int, hkAabb16>, 64, hkContainerHeapAllocator>::~hkInplaceArrayAligned16();
template hkLocalArray<hkAabb16>::~hkLocalArray();
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator new(unsigned __int64, void *);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::operator new(unsigned __int64, void *);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator new(unsigned __int64);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator new(unsigned __int64, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator delete(void *, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::operator delete(void *, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node::operator delete(void *, unsigned __int64);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator delete(void *, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator delete(void *, unsigned __int64);
template bool hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair::operator==(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::KeyPair const &) const;
template OptimizeStruct<unsigned int, unsigned int, hkAabb16> & hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::operator[](int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node & hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::operator[](int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair & hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::operator[](int);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator new[](unsigned __int64, void *);
template void * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator new[](unsigned __int64, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::operator delete[](void *, void *);
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair::operator delete[](void *, void *);
template void hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::_clearAndDeallocate(hkMemoryAllocator &);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair & hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::_pushBack(hkMemoryAllocator &, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *const &);
template void hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::_pushBack(hkMemoryAllocator &, OptimizeStruct<unsigned int, unsigned int, hkAabb16> const &);
template hkResult hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::_setSize(hkMemoryAllocator &, int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *& hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::back();
template OptimizeStruct<unsigned int, unsigned int, hkAabb16> & hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::back();
template void hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::clear();
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>::clear();
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::clear();
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::clear();
template void hkArray<OptimizeStruct<unsigned int, unsigned int, hkAabb16>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::clearAndDeallocate();
template OptimizeStruct<unsigned int, unsigned int, hkAabb16> * hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::expandByUnchecked(int);
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair & hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::getCapacity() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::getCapacity() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::getCapacity() const;
template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node * hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::getNode(unsigned int);
template int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::getNodeBufferSize() const;
template int hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::getSize() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node>::getSize() const;
template int hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>::getSize() const;
template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData::invalidate(int);
template hkBool hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::isEmpty() const;
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::popBack(int);
template void hkArrayBase<OptimizeStruct<unsigned int, unsigned int, hkAabb16>>::popBack(int);
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *, hkContainerHeapAllocator>::pushBack(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *const &);
template void hkArray<OptimizeStruct<unsigned int, unsigned int, hkAabb16>, hkContainerHeapAllocator>::pushBack(OptimizeStruct<unsigned int, unsigned int, hkAabb16> const &);
template void hkArrayBase<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *>::pushBackUnchecked(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const *const &);
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::setSize(int);
template hknpWorld * hkPadSpu<hknpWorld *>::val() const;
template hkBool hkLocalArray<hkAabb16>::wasReallocated() const;

template void hkArrayUtil::construct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::swap<int>(int &, int &);
template hkArray<int, hkContainerTempAllocator>::hkArray(int);
template hkResult hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template int const * hkArrayBase<int>::begin() const;
template void hkArrayBase<int>::pushBackUnchecked(int const &);
template hkResult hkArray<int, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
