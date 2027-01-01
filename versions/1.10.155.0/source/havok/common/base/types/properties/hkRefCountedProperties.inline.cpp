// The inline functions and templates of headers that the original's compiler wrote out for hkRefCountedProperties.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/properties/hkrefcountedproperties.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/properties/hkrefcountedproperties.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::append<hkRefCountedProperties::Entry>(hkArrayBase<hkRefCountedProperties::Entry> const &);
template void hkArrayUtil::construct<hkRefCountedProperties::Entry>(hkRefCountedProperties::Entry *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkRefCountedProperties::Entry>(hkRefCountedProperties::Entry *, int, hkRefCountedProperties::Entry const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefCountedProperties::Entry>(hkRefCountedProperties::Entry *, int, hkTrait::TraitBool<0>);
template hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkRefCountedProperties::Entry>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefCountedProperties::Entry>::hkArrayBase();
template hkRefPtr<hkReferencedObject>::hkRefPtr(hkRefPtr<hkReferencedObject> const &);
template hkRefPtr<hkReferencedObject>::hkRefPtr(hkReferencedObject *);
template hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkRefCountedProperties::Entry>::~hkArrayBase();
template hkRefCountedProperties::Entry & hkArrayBase<hkRefCountedProperties::Entry>::operator[](int);
template struct EmitConversion<hkRefPtr<hkReferencedObject>, hkReferencedObject *>;
template void hkArrayBase<hkRefCountedProperties::Entry>::_append(hkMemoryAllocator &, hkRefCountedProperties::Entry const *, int);
template void hkArrayBase<hkRefCountedProperties::Entry>::_clearAndDeallocate(hkMemoryAllocator &);
template hkRefCountedProperties::Entry & hkArrayBase<hkRefCountedProperties::Entry>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkRefCountedProperties::Entry>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::append(hkRefCountedProperties::Entry const *, int);
template hkRefCountedProperties::Entry const * hkArrayBase<hkRefCountedProperties::Entry>::begin() const;
template void hkArrayBase<hkRefCountedProperties::Entry>::clear();
template void hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::clearAndDeallocate();
template hkRefCountedProperties::Entry & hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkRefCountedProperties::Entry>::getCapacity() const;
template struct Emit<unsigned short (hkRefCountedProperties::Entry::*)() const, &hkRefCountedProperties::Entry::getKey>;
template int hkArrayBase<hkRefCountedProperties::Entry>::getSize() const;
template void hkArrayBase<hkRefCountedProperties::Entry>::removeAt(int);
template void hkRefPtr<hkReferencedObject>::setAndDontIncrementRefCount(hkReferencedObject *);
template struct Emit<void (hkRefCountedProperties::Entry::*)(unsigned short), &hkRefCountedProperties::Entry::setKey>;
template hkReferencedObject * hkRefPtr<hkReferencedObject>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkRefCountedProperties::Entry(); }
#pragma inline_depth()
