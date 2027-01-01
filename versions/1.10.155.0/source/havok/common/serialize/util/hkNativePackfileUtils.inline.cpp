// The inline functions and templates of headers that the original's compiler wrote out for hkNativePackfileUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkResource;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/packfile/binary/hkpackfilesectionheader.h"
#include "havok/common/serialize/util/hknativepackfileutils.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/serialize/resource/hkresource.h"

template void hkArrayUtil::constructWithCopy<hkPackfileSectionHeader *>(hkPackfileSectionHeader **, int, hkPackfileSectionHeader *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<LOCALNAMESPACE::TrackedObjectsArray_Element>(LOCALNAMESPACE::TrackedObjectsArray_Element *, int, LOCALNAMESPACE::TrackedObjectsArray_Element const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkVariant>(hkVariant *, int, hkVariant const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkPackfileSectionHeader *>(hkPackfileSectionHeader **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<LOCALNAMESPACE::TrackedObjectsArray_Element>(LOCALNAMESPACE::TrackedObjectsArray_Element *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVariant>(hkVariant *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkPackfileSectionHeader>(hkPackfileSectionHeader *, int, hkTrait::TraitBool<0>);
template LOCALNAMESPACE::TrackedObjectsArray_Element const * hkAddByteOffsetConst<LOCALNAMESPACE::TrackedObjectsArray_Element>(LOCALNAMESPACE::TrackedObjectsArray_Element const *, __int64);
template hkVariant const * hkAddByteOffsetConst<hkVariant>(hkVariant const *, __int64);
template hkPackfileSectionHeader ** hkAllocateStack<hkPackfileSectionHeader *>(int, char const *);
template void hkDeallocateStack<hkPackfileSectionHeader *>(hkPackfileSectionHeader **, int);
template hkArray<char, hkContainerHeapAllocator>::hkArray<char, hkContainerHeapAllocator>();
template hkArray<hkPackfileSectionHeader *, hkContainerHeapAllocator>::hkArray<hkPackfileSectionHeader *, hkContainerHeapAllocator>();
template hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element, hkContainerHeapAllocator>::hkArray(LOCALNAMESPACE::TrackedObjectsArray_Element *, int, int);
template hkArray<hkVariant, hkContainerHeapAllocator>::hkArray<hkVariant, hkContainerHeapAllocator>();
template hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator>::hkArray(hkPackfileSectionHeader *, int, int);
template hkArrayBase<hkPackfileSectionHeader *>::hkArrayBase<hkPackfileSectionHeader *>();
template hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::hkArrayBase(LOCALNAMESPACE::TrackedObjectsArray_Element *, int, int);
template hkArrayBase<hkVariant>::hkArrayBase<hkVariant>();
template hkArrayBase<hkPackfileSectionHeader>::hkArrayBase(hkPackfileSectionHeader *, int, int);
template hkLocalArray<hkPackfileSectionHeader *>::hkLocalArray(int);
template hkArray<hkPackfileSectionHeader *, hkContainerHeapAllocator>::~hkArray<hkPackfileSectionHeader *, hkContainerHeapAllocator>();
template hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element, hkContainerHeapAllocator>::~hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element, hkContainerHeapAllocator>();
template hkArray<hkVariant, hkContainerHeapAllocator>::~hkArray<hkVariant, hkContainerHeapAllocator>();
template hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator>::~hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator>();
template hkArrayBase<hkPackfileSectionHeader *>::~hkArrayBase<hkPackfileSectionHeader *>();
template hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::~hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>();
template hkArrayBase<hkVariant>::~hkArrayBase<hkVariant>();
template hkArrayBase<hkPackfileSectionHeader>::~hkArrayBase<hkPackfileSectionHeader>();
template hkLocalArray<hkPackfileSectionHeader *>::~hkLocalArray<hkPackfileSectionHeader *>();
template void * hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::operator new(unsigned __int64, void *);
template void * hkArrayBase<hkPackfileSectionHeader>::operator new(unsigned __int64, void *);
template hkPackfileSectionHeader *& hkArrayBase<hkPackfileSectionHeader *>::operator[](int);
template hkPackfileSectionHeader *const & hkArrayBase<hkPackfileSectionHeader *>::operator[](int) const;
template hkVariant & hkArrayBase<hkVariant>::operator[](int);
template hkPackfileSectionHeader & hkArrayBase<hkPackfileSectionHeader>::operator[](int);
template hkPackfileSectionHeader const & hkArrayBase<hkPackfileSectionHeader>::operator[](int) const;
template void hkArrayBase<hkPackfileSectionHeader *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVariant>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkPackfileSectionHeader>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkPackfileSectionHeader *>::_pushBack(hkMemoryAllocator &, hkPackfileSectionHeader *const &);
template void hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::_pushBack(hkMemoryAllocator &, LOCALNAMESPACE::TrackedObjectsArray_Element const &);
template void hkArrayBase<hkVariant>::_pushBack(hkMemoryAllocator &, hkVariant const &);
template LOCALNAMESPACE::TrackedObjectsArray_Element * hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::begin();
template void hkArrayBase<hkPackfileSectionHeader *>::clear();
template void hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::clear();
template void hkArrayBase<hkVariant>::clear();
template void hkArrayBase<hkPackfileSectionHeader>::clear();
template void hkArray<hkPackfileSectionHeader *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkVariant, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator>::clearAndDeallocate();
template LOCALNAMESPACE::TrackedObjectsArray_Element * hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::end();
template int hkArrayBase<hkPackfileSectionHeader *>::getCapacity() const;
template int hkArrayBase<LOCALNAMESPACE::TrackedObjectsArray_Element>::getCapacity() const;
template int hkArrayBase<hkVariant>::getCapacity() const;
template int hkArrayBase<hkPackfileSectionHeader>::getCapacity() const;
template int hkArrayBase<hkVariant>::getSize() const;
template int hkArrayBase<hkPackfileSectionHeader>::getSize() const;
template void hkArray<hkPackfileSectionHeader *, hkContainerHeapAllocator>::pushBack(hkPackfileSectionHeader *const &);
template void hkArray<LOCALNAMESPACE::TrackedObjectsArray_Element, hkContainerHeapAllocator>::pushBack(LOCALNAMESPACE::TrackedObjectsArray_Element const &);
template void hkArray<hkVariant, hkContainerHeapAllocator>::pushBack(hkVariant const &);
template void hkArray<char, hkContainerHeapAllocator>::setSize(int);
template void hkArray<char, hkContainerHeapAllocator>::swap(hkArray<char, hkContainerHeapAllocator> &);
template hkBool hkLocalArray<hkPackfileSectionHeader *>::wasReallocated() const;
