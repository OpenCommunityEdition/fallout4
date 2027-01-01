// The inline functions and templates of headers that the original's compiler wrote out for hkResourceHandle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkClassMemberAccessor;
class __declspec(dllexport) hkResourceBase;
class __declspec(dllexport) hkResourceContainer;
class __declspec(dllexport) hkResourceHandle;
class __declspec(dllexport) hkResourceMap;
class __declspec(dllexport) hkMemoryResourceContainer;
class __declspec(dllexport) hkMemoryResourceHandle;
class __declspec(dllexport) hkContainerResourceMap;
class __declspec(dllexport) hkClassMember;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclassmemberaccessor.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/resourcedatabase/hkresourcehandle.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/common/base/reflection/hkclassmember.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hkMemoryResourceHandle::ExternalLink>(hkMemoryResourceHandle::ExternalLink *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkResourceHandle::Link>(hkResourceHandle::Link *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkResourceContainer *>(hkResourceContainer **, int, hkResourceContainer *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkResourceHandle *>(hkResourceHandle **, int, hkResourceHandle *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkMemoryResourceContainer>>(hkRefPtr<hkMemoryResourceContainer> *, int, hkRefPtr<hkMemoryResourceContainer> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkMemoryResourceHandle>>(hkRefPtr<hkMemoryResourceHandle> *, int, hkRefPtr<hkMemoryResourceHandle> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkResourceHandle *>(hkResourceHandle **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkMemoryResourceHandle::ExternalLink>(hkMemoryResourceHandle::ExternalLink *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkResourceHandle::Link>(hkResourceHandle::Link *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkMemoryResourceContainer>>(hkRefPtr<hkMemoryResourceContainer> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkMemoryResourceHandle>>(hkRefPtr<hkMemoryResourceHandle> *, int, hkTrait::TraitBool<0>);
template hkRefPtr<hkMemoryResourceContainer> const * hkAddByteOffsetConst<hkRefPtr<hkMemoryResourceContainer>>(hkRefPtr<hkMemoryResourceContainer> const *, __int64);
template hkRefPtr<hkMemoryResourceHandle> const * hkAddByteOffsetConst<hkRefPtr<hkMemoryResourceHandle>>(hkRefPtr<hkMemoryResourceHandle> const *, __int64);
template hkArray<hkResourceHandle *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::hkArray();
template hkArray<hkResourceHandle::Link, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkResourceHandle *>::hkArrayBase();
template hkArrayBase<hkMemoryResourceHandle::ExternalLink>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMemoryResourceHandle::ExternalLink>::hkArrayBase();
template hkArrayBase<hkResourceHandle::Link>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::hkArrayBase();
template hkRefPtr<hkMemoryResourceContainer>::hkRefPtr(hkRefPtr<hkMemoryResourceContainer> const &);
template hkRefPtr<hkMemoryResourceContainer>::hkRefPtr(hkMemoryResourceContainer *);
template hkRefPtr<hkMemoryResourceHandle>::hkRefPtr(hkRefPtr<hkMemoryResourceHandle> const &);
template hkRefPtr<hkMemoryResourceHandle>::hkRefPtr(hkMemoryResourceHandle *);
template hkStringMap<hkResourceHandle *, hkContainerHeapAllocator>::hkStringMap();
template hkArray<hkResourceHandle *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkResourceHandle::Link, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkResourceHandle *>::~hkArrayBase();
template hkArrayBase<hkMemoryResourceHandle::ExternalLink>::~hkArrayBase();
template hkArrayBase<hkResourceHandle::Link>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::~hkArrayBase();
template hkRefPtr<hkMemoryResourceContainer>::~hkRefPtr();
template hkRefPtr<hkMemoryResourceHandle>::~hkRefPtr();
template hkStringMap<hkResourceHandle *, hkContainerHeapAllocator>::~hkStringMap();
template void hkRefPtr<hkMemoryResourceContainer>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkMemoryResourceHandle>::operator delete(void *, unsigned __int64);
template hkResourceHandle *& hkArrayBase<hkResourceHandle *>::operator[](int);
template hkMemoryResourceHandle::ExternalLink & hkArrayBase<hkMemoryResourceHandle::ExternalLink>::operator[](int);
template hkResourceHandle::Link & hkArrayBase<hkResourceHandle::Link>::operator[](int);
template hkRefPtr<hkMemoryResourceContainer> & hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::operator[](int);
template hkRefPtr<hkMemoryResourceContainer> const & hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::operator[](int) const;
template hkRefPtr<hkMemoryResourceHandle> const & hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkMemoryResourceContainer>, hkMemoryResourceContainer *>;
template struct EmitConversion<hkRefPtr<hkMemoryResourceHandle>, hkMemoryResourceHandle *>;
template hkMemoryResourceContainer * hkRefPtr<hkMemoryResourceContainer>::operator->() const;
template void hkArrayBase<hkResourceHandle *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkResourceHandle::Link>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkMemoryResourceHandle::ExternalLink & hkArrayBase<hkMemoryResourceHandle::ExternalLink>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkResourceContainer *>::_pushBack(hkMemoryAllocator &, hkResourceContainer *const &);
template void hkArrayBase<hkResourceHandle *>::_pushBack(hkMemoryAllocator &, hkResourceHandle *const &);
template void hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkMemoryResourceContainer> const &);
template void hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkMemoryResourceHandle> const &);
template hkResult hkArrayBase<hkResourceHandle::Link>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkResourceHandle *>::clear();
template void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::clear();
template void hkArrayBase<hkResourceHandle::Link>::clear();
template void hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::clear();
template void hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::clear();
template void hkArray<hkResourceHandle *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkResourceHandle::Link, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>::clearAndDeallocate();
template hkResourceHandle::Link * hkArrayBase<hkResourceHandle::Link>::expandByUnchecked(int);
template hkMemoryResourceHandle::ExternalLink & hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkResourceContainer *>::getCapacity() const;
template int hkArrayBase<hkResourceHandle *>::getCapacity() const;
template int hkArrayBase<hkMemoryResourceHandle::ExternalLink>::getCapacity() const;
template int hkArrayBase<hkResourceHandle::Link>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::getCapacity() const;
template int hkArrayBase<hkResourceHandle *>::getSize() const;
template int hkArrayBase<hkMemoryResourceHandle::ExternalLink>::getSize() const;
template int hkArrayBase<hkResourceHandle::Link>::getSize() const;
template int hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::getSize() const;
template int hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::getSize() const;
template hkResourceHandle * hkStringMap<hkResourceHandle *, hkContainerHeapAllocator>::getWithDefault(char const *, hkResourceHandle *) const;
template int hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::indexOf(hkRefPtr<hkMemoryResourceContainer> const &, int, int) const;
template int hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::indexOf(hkRefPtr<hkMemoryResourceHandle> const &, int, int) const;
template void hkStringMap<hkResourceHandle *, hkContainerHeapAllocator>::insert(char const *, hkResourceHandle *);
template void hkArrayBase<hkResourceHandle::Link>::popBack(int);
template void hkArray<hkResourceContainer *, hkContainerHeapAllocator>::pushBack(hkResourceContainer *const &);
template void hkArray<hkResourceHandle *, hkContainerHeapAllocator>::pushBack(hkResourceHandle *const &);
template void hkArray<hkRefPtr<hkMemoryResourceContainer>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkMemoryResourceContainer> const &);
template void hkArray<hkRefPtr<hkMemoryResourceHandle>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkMemoryResourceHandle> const &);
template void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::removeAt(int);
template void hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::removeAt(int);
template void hkArrayBase<hkRefPtr<hkMemoryResourceContainer>>::removeAtAndCopy(int);
template void hkArrayBase<hkRefPtr<hkMemoryResourceHandle>>::removeAtAndCopy(int);
template hkResult hkArray<hkResourceHandle::Link, hkContainerHeapAllocator>::reserve(int);
template hkMemoryResourceContainer * hkRefPtr<hkMemoryResourceContainer>::val() const;
template hkMemoryResourceHandle * hkRefPtr<hkMemoryResourceHandle>::val() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkMemoryResourceHandle::ExternalLink(); }
void EmitCall2(void *p) { ::new (p) hkResourceHandle::Link(); }
#pragma inline_depth()
