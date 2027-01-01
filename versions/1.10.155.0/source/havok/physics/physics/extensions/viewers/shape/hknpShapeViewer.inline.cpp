// The inline functions and templates of headers that the original's compiler wrote out for hknpShapeViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpShapeViewer;
class __declspec(dllexport) hknpProcessContext;
class __declspec(dllexport) hknpViewer;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/viewers/hknpprocesscontext.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.h"
#include "havok/physics/physics/extensions/viewers/shape/hknpshapeviewer.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_max2_int_unsigned_int)(int, unsigned int) = &hkMath::max2<int, unsigned int>;
template hkSignal2<hknpWorld *, hknpBodyId>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpShapeViewer *, char const *);
template hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpShapeViewerEx *, char const *);
template int hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template unsigned __int64 hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::StoreCast<hknpShape const *>(hknpShape const *);
template void hkArrayUtil::construct<hknpShapeViewer::Group *>(hknpShapeViewer::Group **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hknpShapeViewerImpl::ShapeDisplayGeometry *>(hknpShapeViewerImpl::ShapeDisplayGeometry **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkTransformf>(hkTransformf *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpShapeViewer::Group *>(hknpShapeViewer::Group **, int, hknpShapeViewer::Group *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpShapeViewer::WorldData *>(hknpShapeViewer::WorldData **, int, hknpShapeViewer::WorldData *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShapeViewer::Group *>(hknpShapeViewer::Group **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShapeViewerImpl::ShapeDisplayGeometry *>(hknpShapeViewerImpl::ShapeDisplayGeometry **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpShapeViewer::WorldData *>(hknpShapeViewer::WorldData **, int, hkTrait::TraitBool<1>);
template void hkAlgorithm::explicitStackQuickSort<BodySortData>(BodySortData *, int);
template void hkAlgorithm::explicitStackQuickSort<hknpBodyId>(hknpBodyId *, int);
template BodySortData * hkAllocateStack<BodySortData>(int, char const *);
template void hkDeallocateStack<BodySortData>(BodySortData *, int);
template void hkReferencedObject::removeReferences<hknpShapeViewerImpl::ShapeDisplayGeometry>(hknpShapeViewerImpl::ShapeDisplayGeometry const *const *, int, int);
template hkSignal2<hknpWorld *, hknpBodyId>::Slot * hkSignal2<hknpWorld *, hknpBodyId>::subscribe<hknpShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>(hknpShapeViewer *, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId), char const *);
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpShapeViewer *, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId), char const *);
template hkArray<hknpShapeViewer::Group *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpShapeViewerImpl::ShapeDisplayGeometry *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpShapeViewer::WorldData *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpShapeViewer::Group *>::hkArrayBase();
template hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::hkArrayBase();
template hkArrayBase<hknpShapeViewer::WorldData *>::hkArrayBase();
template hkFixedArray<BodySortData>::hkFixedArray();
template hkInplaceArray<hknpBodyId, 1, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalBuffer<BodySortData>::hkLocalBuffer(int, char const *);
template hkMap<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps, hkContainerHeapAllocator>::hkMap(int);
template hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::hkMapBase(hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::InternalInitializer);
template hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::hkMapBase(void *, int);
template hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::hkMapBase();
template hkPadSpu<BodySortData *>::hkPadSpu();
template hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry>::hkRefPtr(hknpShapeViewerImpl::ShapeDisplayGeometry *);
template hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry>::hkRefPtr();
template hkRefPtr<hknpShapeViewerImpl::UpdateDisplayGroupsTask>::hkRefPtr();
template hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::~MemberSlot();
template hkArray<hknpShapeViewer::Group *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpShapeViewerImpl::ShapeDisplayGeometry *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpShapeViewer::WorldData *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpShapeViewer::Group *>::~hkArrayBase();
template hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::~hkArrayBase();
template hkArrayBase<hknpShapeViewer::WorldData *>::~hkArrayBase();
template hkInplaceArray<hknpBodyId, 1, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalBuffer<BodySortData>::~hkLocalBuffer();
template hkMap<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps, hkContainerHeapAllocator>::~hkMap();
template hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::~hkMapBase();
template hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry>::~hkRefPtr();
template hkRefPtr<hknpShapeViewerImpl::UpdateDisplayGroupsTask>::~hkRefPtr();
template hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::Slot::~Slot();
template void * hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::operator new(unsigned __int64);
template void * hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::operator new(unsigned __int64);
template void * hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::operator new(unsigned __int64, void *);
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::operator delete(void *, unsigned __int64);
template void hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::operator delete(void *, void *);
template void hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::operator delete(void *, unsigned __int64);
template void hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::Slot::operator delete(void *, unsigned __int64);
template void hkPadSpu<BodySortData *>::operator=(BodySortData *);
template void hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry>::operator=(hknpShapeViewerImpl::ShapeDisplayGeometry *);
template hknpShapeViewer::Group *& hkArrayBase<hknpShapeViewer::Group *>::operator[](int);
template hknpShapeViewerImpl::ShapeDisplayGeometry *& hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::operator[](int);
template hknpShapeViewerImpl::ShapeDisplayGeometry *const & hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::operator[](int) const;
template hknpShapeViewer::WorldData *& hkArrayBase<hknpShapeViewer::WorldData *>::operator[](int);
template hknpShapeViewer::WorldData *const & hkArrayBase<hknpShapeViewer::WorldData *>::operator[](int) const;
template BodySortData & hkFixedArray<BodySortData>::operator[](int);
template struct EmitConversion<hkPadSpu<BodySortData *>, BodySortData *>;
template struct EmitConversion<hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry>, hknpShapeViewerImpl::ShapeDisplayGeometry *>;
template struct EmitConversion<hkRefPtr<hknpShapeViewerImpl::UpdateDisplayGroupsTask>, hknpShapeViewerImpl::UpdateDisplayGroupsTask *>;
template hknpShapeViewerImpl::ShapeDisplayGeometry * hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry>::operator->() const;
template hknpShapeViewerImpl::UpdateDisplayGroupsTask * hkRefPtr<hknpShapeViewerImpl::UpdateDisplayGroupsTask>::operator->() const;
template unsigned int hkAlgorithm::less<hknpBodyId>::operator()(hknpBodyId const &, hknpBodyId const &);
template void * hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::operator new[](unsigned __int64, void *);
template void hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::operator delete[](void *, void *);
template void hkArrayBase<hknpShapeViewer::Group *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpShapeViewer::WorldData *>::_clearAndDeallocate(hkMemoryAllocator &);
template hknpShapeViewerImpl::ShapeDisplayGeometry *& hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hknpShapeViewer::Group *>::_pushBack(hkMemoryAllocator &, hknpShapeViewer::Group *const &);
template void hkArrayBase<hknpShapeViewer::WorldData *>::_pushBack(hkMemoryAllocator &, hknpShapeViewer::WorldData *const &);
template hkResult hkArrayBase<hknpShapeViewer::Group *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkTransformf>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpShapeViewer::Group *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkTransformf>::_setSize(hkMemoryAllocator &, int);
template hknpShapeViewerImpl::ShapeDisplayGeometry ** hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::begin();
template hkTransformf * hkArrayBase<hkTransformf>::begin();
template BodySortData * hkFixedArray<BodySortData>::begin();
template void hkSignal2<hknpWorld *, hknpBodyId>::MemberSlot<hknpShapeViewer, void (hknpShapeViewer::*)(hknpWorld const *, hknpBodyId)>::call(hknpWorld *, hknpBodyId);
template void hkArrayBase<hknpShapeViewer::Group *>::clear();
template void hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::clear();
template void hkArrayBase<hknpShapeViewer::WorldData *>::clear();
template void hkArray<hknpShapeViewer::Group *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpShapeViewerImpl::ShapeDisplayGeometry *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpShapeViewer::WorldData *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::clearAndDeallocate(hkMemoryAllocator &);
template hknpShapeViewerImpl::ShapeDisplayGeometry *& hkArray<hknpShapeViewerImpl::ShapeDisplayGeometry *, hkContainerHeapAllocator>::expandOne();
template hkResult hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::get(hknpShapeViewer::GroupKey, int *) const;
template hkResult hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::get(hknpShape const *, int *) const;
template int hkArrayBase<hknpShapeViewer::Group *>::getCapacity() const;
template int hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::getCapacity() const;
template int hkArrayBase<hknpShapeViewer::WorldData *>::getCapacity() const;
template int hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::getCapacity() const;
template hknpShapeViewer::GroupKey hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::getKey(Dummy *) const;
template int hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::getMemSize() const;
template void * hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::getMemStart() const;
template int hkArrayBase<hknpShapeViewer::Group *>::getSize() const;
template int hkArrayBase<hknpShapeViewerImpl::ShapeDisplayGeometry *>::getSize() const;
template int hkArrayBase<hknpShapeViewer::WorldData *>::getSize() const;
template int hkArrayBase<hkTransformf>::getSize() const;
template int hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::getSize() const;
template int hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::getSizeInBytesFor(int);
template int hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::getValue(Dummy *) const;
template hkBool hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::hasKey(hknpShapeViewer::GroupKey) const;
template int hkArrayBase<hknpShapeViewer::Group *>::indexOf(hknpShapeViewer::Group *const &, int, int) const;
template int hkArrayBase<hknpShapeViewer::WorldData *>::indexOf(hknpShapeViewer::WorldData *const &, int, int) const;
template unsigned int hkMap<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps, hkContainerHeapAllocator>::insert(hknpShapeViewer::GroupKey, int);
template unsigned int hkPointerMap<hknpShape const *, int, hkContainerHeapAllocator>::insert(hknpShape const *, int);
template hkBool hkArrayBase<hknpShapeViewer::Group *>::isEmpty() const;
template hkBool hkArrayBase<hkTransformf>::isEmpty() const;
template unsigned int hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::isPower2(unsigned int);
template hkBool hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::isValid(Dummy *) const;
template void hkArray<hknpShapeViewer::Group *, hkContainerHeapAllocator>::pushBack(hknpShapeViewer::Group *const &);
template void hkArray<hknpShapeViewer::WorldData *, hkContainerHeapAllocator>::pushBack(hknpShapeViewer::WorldData *const &);
template hkResult hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::remove(hknpShapeViewer::GroupKey);
template void hkMap<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps, hkContainerHeapAllocator>::reserve(int);
template void hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::reserve(hkMemoryAllocator &, int);
template void hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry>::setAndDontIncrementRefCount(hknpShapeViewerImpl::ShapeDisplayGeometry *);
template void hkRefPtr<hknpShapeViewerImpl::UpdateDisplayGroupsTask>::setAndDontIncrementRefCount(hknpShapeViewerImpl::UpdateDisplayGroupsTask *);
template void hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::setOwnedData(void *, int, int);
template void hkArray<hknpShapeViewer::Group *, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkTransformf, hkContainerHeapAllocator>::setSize(int);
template void hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::setValue(Dummy *, int);
template unsigned int hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::tryInsert(hkMemoryAllocator &, hknpShapeViewer::GroupKey, int, hkResult &);
template BodySortData * hkPadSpu<BodySortData *>::val() const;
template hknpShapeViewerImpl::ShapeDisplayGeometry * hkRefPtr<hknpShapeViewerImpl::ShapeDisplayGeometry>::val() const;
template hknpShapeViewerImpl::UpdateDisplayGroupsTask * hkRefPtr<hknpShapeViewerImpl::UpdateDisplayGroupsTask>::val() const;
template hkBool hkMapBase<hknpShapeViewer::GroupKey, int, hknpShapeViewer::GroupKey::MapOps>::wasReallocated() const;
