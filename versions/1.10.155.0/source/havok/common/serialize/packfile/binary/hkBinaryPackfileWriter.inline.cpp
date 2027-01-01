// The inline functions and templates of headers that the original's compiler wrote out for hkBinaryPackfileWriter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkPackfileSectionHeader;
class __declspec(dllexport) hkSubStreamWriter;
class __declspec(dllexport) hkBinaryPackfileWriter;
class __declspec(dllexport) hkRelocationInfo;
class __declspec(dllexport) hkStructureLayout;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/stringmap/hkstringmap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/system/io/writer/substream/hksubstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/packfile/binary/hkbinarypackfilewriter.h"
#include "havok/common/serialize/packfile/binary/hkbinarypackfilewriter.local.h"
#include "havok/common/serialize/packfile/binary/hkpackfilesectionheader.h"
#include "havok/common/serialize/serialize/hkrelocationinfo.h"
#include "havok/common/serialize/util/hkstructurelayout.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/serialize/util/hkstructurelayout.h"

template char const * hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::LoadCast<char const *>(unsigned __int64);
template void const * hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::LoadCast<void const *>(unsigned __int64);
template void hkArrayUtil::construct<hkRelocationInfo::Global>(hkRelocationInfo::Global *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkRelocationInfo::Import>(hkRelocationInfo::Import *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<WriteLocation>(WriteLocation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkPackfileSectionHeader>(hkPackfileSectionHeader *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkRelocationInfo>(hkRelocationInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRelocationInfo::Local>(hkRelocationInfo::Local *, int, hkRelocationInfo::Local const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<WriteLocation>(WriteLocation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRelocationInfo>(hkRelocationInfo *, int, hkTrait::TraitBool<0>);
template void hkMemUtil::memCpyOneAligned<32, 8>(void *, void const *);
template hkArray<WriteLocation, hkContainerHeapAllocator>::hkArray();
template hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRelocationInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<WriteLocation>::hkArrayBase();
template hkArrayBase<hkPackfileSectionHeader>::hkArrayBase();
template hkArrayBase<hkRelocationInfo>::hkArrayBase();
template hkInplaceArray<char, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<WriteLocation, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRelocationInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<WriteLocation>::~hkArrayBase();
template hkArrayBase<hkRelocationInfo>::~hkArrayBase();
template hkInplaceArray<char, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template hkRelocationInfo::Finish const & hkArrayBase<hkRelocationInfo::Finish>::operator[](int) const;
template hkRelocationInfo::Global const & hkArrayBase<hkRelocationInfo::Global>::operator[](int) const;
template hkRelocationInfo::Import & hkArrayBase<hkRelocationInfo::Import>::operator[](int);
template hkRelocationInfo::Local & hkArrayBase<hkRelocationInfo::Local>::operator[](int);
template WriteLocation & hkArrayBase<WriteLocation>::operator[](int);
template hkRelocationInfo & hkArrayBase<hkRelocationInfo>::operator[](int);
template char const * hkPointerMapCast<char const *, unsigned __int64>::LoadCast(unsigned __int64);
template void hkArrayBase<WriteLocation>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkRelocationInfo::Import & hkArrayBase<hkRelocationInfo::Import>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Local>::_pushBack(hkMemoryAllocator &, hkRelocationInfo::Local const &);
template hkResult hkArrayBase<hkRelocationInfo::Global>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<WriteLocation>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkPackfileSectionHeader>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRelocationInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<char>::_setSize(hkMemoryAllocator &, int, char const &);
template void hkArrayBase<hkRelocationInfo::Global>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<WriteLocation>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkPackfileSectionHeader>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkRelocationInfo>::_setSize(hkMemoryAllocator &, int);
template hkRelocationInfo::Local * hkArrayBase<hkRelocationInfo::Local>::begin();
template hkPackfileSectionHeader * hkArrayBase<hkPackfileSectionHeader>::begin();
template void hkArrayBase<WriteLocation>::clear();
template void hkArrayBase<hkRelocationInfo>::clear();
template void hkArray<WriteLocation, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRelocationInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template hkRelocationInfo::Import & hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::expandOne();
template hkResult hkPointerMap<void const *, int, hkContainerHeapAllocator>::get(void const *, int *) const;
template int hkArrayBase<WriteLocation>::getCapacity() const;
template int hkArrayBase<hkRelocationInfo>::getCapacity() const;
template Dummy * hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::getIterator() const;
template void const * hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::getNext(Dummy *) const;
template int hkArrayBase<hkRelocationInfo::Finish>::getSize() const;
template int hkArrayBase<hkRelocationInfo::Import>::getSize() const;
template int hkArrayBase<hkRelocationInfo::Local>::getSize() const;
template char const * hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::getValue(Dummy *) const;
template char const * hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::getWithDefault(void const *, char const *) const;
template int hkStringMap<int, hkContainerHeapAllocator>::getWithDefault(char const *, int) const;
template hkBool hkStringMap<unsigned int, hkContainerHeapAllocator>::hasKey(char const *) const;
template hkBool hkPointerMap<void const *, char const *, hkContainerHeapAllocator>::isValid(Dummy *) const;
template void hkArray<hkRelocationInfo::Local, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Local const &);
template void hkArrayBase<hkRelocationInfo::Global>::removeAt(int);
template void hkArray<char, hkContainerHeapAllocator>::setSize(int, char const &);
template void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::setSize(int);
template void hkArray<WriteLocation, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkPackfileSectionHeader, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkRelocationInfo, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::swap(hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator> &);
template void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::swap(hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator> &);
template void hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator>::swap(hkArray<hkRelocationInfo::Import, hkContainerHeapAllocator> &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, int a0, int a1) { ::new (p) hkRelocationInfo::Local(a0, a1); }
#pragma inline_depth()
