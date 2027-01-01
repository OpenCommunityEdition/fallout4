// The inline functions and templates of headers that the original's compiler wrote out for hkMultipleVertexBuffer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMultipleVertexBuffer;

#include <new>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/memory/hkmemorymeshvertexbuffer.h"
#include "havok/common/geometryutilities/mesh/multiplevertexbuffer/hkmultiplevertexbuffer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hkMultipleVertexBuffer::ElementInfo>(hkMultipleVertexBuffer::ElementInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkMultipleVertexBuffer::LockedElement>(hkMultipleVertexBuffer::LockedElement *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkMultipleVertexBuffer::VertexBufferInfo>(hkMultipleVertexBuffer::VertexBufferInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkMultipleVertexBuffer::ElementInfo>(hkMultipleVertexBuffer::ElementInfo *, int, hkMultipleVertexBuffer::ElementInfo const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkMultipleVertexBuffer::VertexBufferInfo>(hkMultipleVertexBuffer::VertexBufferInfo *, int, hkMultipleVertexBuffer::VertexBufferInfo const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMultipleVertexBuffer::ElementInfo>(hkMultipleVertexBuffer::ElementInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMultipleVertexBuffer::LockedElement>(hkMultipleVertexBuffer::LockedElement *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkMultipleVertexBuffer::VertexBufferInfo>(hkMultipleVertexBuffer::VertexBufferInfo *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::quickSort<hkMultipleVertexBuffer::LockedElement, bool (*)(hkMultipleVertexBuffer::LockedElement const &, hkMultipleVertexBuffer::LockedElement const &)>(hkMultipleVertexBuffer::LockedElement *, int, bool (*)(hkMultipleVertexBuffer::LockedElement const &, hkMultipleVertexBuffer::LockedElement const &));
template void hkAlgorithm::quickSortRecursive<hkMultipleVertexBuffer::LockedElement, bool (*)(hkMultipleVertexBuffer::LockedElement const &, hkMultipleVertexBuffer::LockedElement const &)>(hkMultipleVertexBuffer::LockedElement *, int, int, bool (*)(hkMultipleVertexBuffer::LockedElement const &, hkMultipleVertexBuffer::LockedElement const &));
template hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkMultipleVertexBuffer::LockedElement, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkMultipleVertexBuffer::LockedElement, hkContainerHeapAllocator>::hkArray();
template hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::hkArrayBase();
template hkArrayBase<hkMultipleVertexBuffer::LockedElement>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMultipleVertexBuffer::LockedElement>::hkArrayBase();
template hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::hkArrayBase();
template hkRefPtr<hkMemoryMeshVertexBuffer>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkMemoryMeshVertexBuffer>::hkRefPtr();
template hkRefPtr<hkMeshVertexBuffer>::hkRefPtr();
template hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkMultipleVertexBuffer::LockedElement, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::~hkArrayBase();
template hkArrayBase<hkMultipleVertexBuffer::LockedElement>::~hkArrayBase();
template hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::~hkArrayBase();
template hkRefPtr<hkMemoryMeshVertexBuffer>::~hkRefPtr();
template hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator> & hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>::operator=(hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator> const &);
template hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator> & hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>::operator=(hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkMemoryMeshVertexBuffer>::operator=(hkMemoryMeshVertexBuffer *);
template void hkRefPtr<hkMeshVertexBuffer>::operator=(hkRefPtr<hkMeshVertexBuffer> const &);
template hkMultipleVertexBuffer::ElementInfo & hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::operator[](int);
template hkMultipleVertexBuffer::LockedElement & hkArrayBase<hkMultipleVertexBuffer::LockedElement>::operator[](int);
template hkMultipleVertexBuffer::VertexBufferInfo & hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::operator[](int);
template struct EmitConversion<hkRefPtr<hkMemoryMeshVertexBuffer>, hkMemoryMeshVertexBuffer *>;
template hkMemoryMeshVertexBuffer * hkRefPtr<hkMemoryMeshVertexBuffer>::operator->() const;
template hkMeshVertexBuffer * hkRefPtr<hkMeshVertexBuffer>::operator->() const;
template void hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMultipleVertexBuffer::LockedElement>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkMultipleVertexBuffer::ElementInfo & hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::_expandOne(hkMemoryAllocator &);
template hkMultipleVertexBuffer::VertexBufferInfo & hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMultipleVertexBuffer::LockedElement>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMultipleVertexBuffer::LockedElement>::_setSize(hkMemoryAllocator &, int);
template hkMultipleVertexBuffer::LockedElement * hkArrayBase<hkMultipleVertexBuffer::LockedElement>::begin();
template void hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::clear();
template void hkArrayBase<hkMultipleVertexBuffer::LockedElement>::clear();
template void hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::clear();
template void hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkMultipleVertexBuffer::LockedElement, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::copy(hkMultipleVertexBuffer::ElementInfo *, hkMultipleVertexBuffer::ElementInfo const *, int);
template void hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::copy(hkMultipleVertexBuffer::VertexBufferInfo *, hkMultipleVertexBuffer::VertexBufferInfo const *, int);
template hkArrayBase<hkMultipleVertexBuffer::ElementInfo> & hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkMultipleVertexBuffer::ElementInfo> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo> & hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo> const &, hkTrait::TraitBool<0>);
template hkMultipleVertexBuffer::LockedElement * hkArrayBase<hkMultipleVertexBuffer::LockedElement>::end();
template hkMultipleVertexBuffer::ElementInfo & hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>::expandOne();
template hkMultipleVertexBuffer::VertexBufferInfo & hkArray<hkMultipleVertexBuffer::VertexBufferInfo, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::getCapacity() const;
template int hkArrayBase<hkMultipleVertexBuffer::LockedElement>::getCapacity() const;
template int hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::getCapacity() const;
template int hkArrayBase<hkMultipleVertexBuffer::ElementInfo>::getSize() const;
template int hkArrayBase<hkMultipleVertexBuffer::LockedElement>::getSize() const;
template int hkArrayBase<hkMultipleVertexBuffer::VertexBufferInfo>::getSize() const;
template void hkArray<hkMultipleVertexBuffer::LockedElement, hkContainerHeapAllocator>::setSize(int);
template void hkArrayBase<hkMultipleVertexBuffer::LockedElement>::setSizeUnchecked(int);
template hkMemoryMeshVertexBuffer * hkRefPtr<hkMemoryMeshVertexBuffer>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkMeshVertexBuffer::PartialLockInput(); }
void EmitCall2(void *p) { ::new (p) hkMultipleVertexBuffer::VertexBufferInfo(); }
#pragma inline_depth()
