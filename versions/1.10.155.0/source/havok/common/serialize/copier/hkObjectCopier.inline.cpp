// The inline functions and templates of headers that the original's compiler wrote out for hkObjectCopier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkObjectCopier;
class __declspec(dllexport) hkRelocationInfo;
class __declspec(dllexport) hkClassMember;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/relarray/hkrelarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/copier/hkobjectcopier.h"
#include "havok/common/serialize/copier/hkobjectcopier.local.h"
#include "havok/common/serialize/serialize/hkrelocationinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/common/base/reflection/hkclassmember.h"

template void hkArrayUtil::constructWithCopy<hkRelocationInfo::Finish>(hkRelocationInfo::Finish *, int, hkRelocationInfo::Finish const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkRelocationInfo::Global>(hkRelocationInfo::Global *, int, hkRelocationInfo::Global const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<RelArrayFixup>(RelArrayFixup *, int, hkTrait::TraitBool<0>);
template hkArray<RelArrayFixup, hkContainerTempAllocator>::hkArray();
template hkArrayBase<RelArrayFixup>::hkArrayBase();
template hkLocalArray<char>::hkLocalArray(int);
template hkArray<RelArrayFixup, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<RelArrayFixup>::~hkArrayBase();
template hkLocalArray<char>::~hkLocalArray();
template RelArrayFixup & hkArrayBase<RelArrayFixup>::operator[](int);
template void hkArrayBase<RelArrayFixup>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRelocationInfo::Finish>::_pushBack(hkMemoryAllocator &, hkRelocationInfo::Finish const &);
template void hkArrayBase<hkRelocationInfo::Global>::_pushBack(hkMemoryAllocator &, hkRelocationInfo::Global const &);
template void hkArrayBase<RelArrayFixup>::_pushBack(hkMemoryAllocator &, RelArrayFixup const &);
template unsigned int * hkFixedArray<unsigned int>::begin();
template char const * hkRelArray<char>::begin() const;
template void hkArrayBase<RelArrayFixup>::clear();
template void hkArray<RelArrayFixup, hkContainerTempAllocator>::clearAndDeallocate();
template unsigned int hkFlags<hkObjectCopier::ObjectCopierFlagBits, unsigned int>::get(unsigned int) const;
template int hkArrayBase<RelArrayFixup>::getCapacity() const;
template int hkArrayBase<RelArrayFixup>::getSize() const;
template void hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Finish const &);
template void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Global const &);
template void hkArray<RelArrayFixup, hkContainerTempAllocator>::pushBack(RelArrayFixup const &);
template hkBool hkLocalArray<char>::wasReallocated() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, int a0, const char * a1) { ::new (p) hkRelocationInfo::Finish(a0, a1); }
void EmitCall2(void *p, int a0, void * a1, const hkClass * a2, unsigned int a3) { ::new (p) hkRelocationInfo::Global(a0, a1, a2, a3); }
#pragma inline_depth()
