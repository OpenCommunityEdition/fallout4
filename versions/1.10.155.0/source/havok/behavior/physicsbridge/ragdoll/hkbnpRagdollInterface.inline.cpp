// The inline functions and templates of headers that the original's compiler wrote out for hkbnpRagdollInterface.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbRagdollInterface;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"

template hkReferencedObject ** hkMemoryAllocator::_bufAlloc<hkReferencedObject *>(int &);
template void hkMemoryAllocator::_bufFree<hkReferencedObject *>(void *, int);
template void hkArrayUtil::construct<hkRefPtr<hkReferencedObject>>(hkRefPtr<hkReferencedObject> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkReferencedObject *>(hkReferencedObject **, int, hkReferencedObject *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkReferencedObject *>(hkReferencedObject **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRefPtr<hkReferencedObject>>(hkRefPtr<hkReferencedObject> *, int, hkTrait::TraitBool<0>);
template void hkReferencedObject::removeReferences<hkReferencedObject>(hkReferencedObject const *const *, int, int);
template hkArray<hkReferencedObject *, hkContainerHeapAllocator>::hkArray<hkReferencedObject *, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>();
template hkArrayBase<hkReferencedObject *>::hkArrayBase<hkReferencedObject *>();
template hkArrayBase<hkRefPtr<hkReferencedObject>>::hkArrayBase<hkRefPtr<hkReferencedObject>>();
template hkArray<hkReferencedObject *, hkContainerHeapAllocator>::~hkArray<hkReferencedObject *, hkContainerHeapAllocator>();
template hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>();
template hkArrayBase<hkReferencedObject *>::~hkArrayBase<hkReferencedObject *>();
template hkArrayBase<hkRefPtr<hkReferencedObject>>::~hkArrayBase<hkRefPtr<hkReferencedObject>>();
template void hkRefPtr<hkReferencedObject>::operator delete(void *, unsigned __int64);
template hkArray<hkReferencedObject *, hkContainerHeapAllocator> & hkArray<hkReferencedObject *, hkContainerHeapAllocator>::operator=(hkArray<hkReferencedObject *, hkContainerHeapAllocator> const &);
template hkReferencedObject *& hkArrayBase<hkReferencedObject *>::operator[](int);
template hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> const & hkArrayBase<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>>::operator[](int) const;
template hkRefPtr<hkReferencedObject> const & hkArrayBase<hkRefPtr<hkReferencedObject>>::operator[](int) const;
template void hkArrayBase<hkReferencedObject *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkReferencedObject>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkRefPtr<hkReferencedObject> & hkArrayBase<hkRefPtr<hkReferencedObject>>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkReferencedObject *>::_pushBack(hkMemoryAllocator &, hkReferencedObject *const &);
template hkResult hkArrayBase<hkRefPtr<hkReferencedObject>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkReferencedObject *>::_reserveExactly(hkMemoryAllocator &, int);
template hkReferencedObject ** hkArrayBase<hkReferencedObject *>::begin();
template void hkArrayBase<hkReferencedObject *>::clear();
template void hkArrayBase<hkRefPtr<hkReferencedObject>>::clear();
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkReferencedObject *>::copy(hkReferencedObject **, hkReferencedObject *const *, int);
template hkArrayBase<hkReferencedObject *> & hkArrayBase<hkReferencedObject *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkReferencedObject *> const &, hkTrait::TraitBool<1>);
template hkRefPtr<hkReferencedObject> & hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkReferencedObject *>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkReferencedObject>>::getCapacity() const;
template int hkArrayBase<hkReferencedObject *>::getSize() const;
template int hkArrayBase<int>::indexOf(int const &, int, int) const;
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::pushBack(hkReferencedObject *const &);
template hkResult hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkReferencedObject *, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<hkReferencedObject *, hkContainerHeapAllocator>::swap(hkArray<hkReferencedObject *, hkContainerHeapAllocator> &);
