// The inline functions and templates of headers that the original's compiler wrote out for hkRefCountedProperties.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/properties/hkrefcountedproperties.h"

template void hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::append<hkRefCountedProperties::Entry>(hkArrayBase<hkRefCountedProperties::Entry> const &);
template void hkArrayUtil::constructWithArray<hkRefCountedProperties::Entry>(hkRefCountedProperties::Entry *, int, hkRefCountedProperties::Entry const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefCountedProperties::Entry>(hkRefCountedProperties::Entry *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>();
template hkArrayBase<hkRefCountedProperties::Entry>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefCountedProperties::Entry>::hkArrayBase<hkRefCountedProperties::Entry>();
template hkRefPtr<hkReferencedObject>::hkRefPtr(hkRefPtr<hkReferencedObject> const &);
template hkRefPtr<hkReferencedObject>::hkRefPtr(hkReferencedObject *);
template hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::~hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>();
template hkArrayBase<hkRefCountedProperties::Entry>::~hkArrayBase<hkRefCountedProperties::Entry>();
template hkRefCountedProperties::Entry & hkArrayBase<hkRefCountedProperties::Entry>::operator[](int);
template void hkArrayBase<hkRefCountedProperties::Entry>::_append(hkMemoryAllocator &, hkRefCountedProperties::Entry const *, int);
template void hkArrayBase<hkRefCountedProperties::Entry>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkRefCountedProperties::Entry>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::append(hkRefCountedProperties::Entry const *, int);
template hkRefCountedProperties::Entry const * hkArrayBase<hkRefCountedProperties::Entry>::begin() const;
template void hkArrayBase<hkRefCountedProperties::Entry>::clear();
template void hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRefCountedProperties::Entry>::getCapacity() const;
template int hkArrayBase<hkRefCountedProperties::Entry>::getSize() const;
template void hkArrayBase<hkRefCountedProperties::Entry>::removeAt(int);
template void hkRefPtr<hkReferencedObject>::setAndDontIncrementRefCount(hkReferencedObject *);
template hkReferencedObject * hkRefPtr<hkReferencedObject>::val() const;
