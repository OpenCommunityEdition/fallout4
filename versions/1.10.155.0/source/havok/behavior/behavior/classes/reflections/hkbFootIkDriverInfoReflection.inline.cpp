// The inline functions and templates of headers that the original's compiler wrote out for hkbFootIkDriverInfoReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbFootIkDriverInfo;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/driver/footik/hkbfootikdriverinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkbFootIkDriverInfo::Leg>(hkbFootIkDriverInfo::Leg *, int, hkTrait::TraitBool<0>);
template hkArray<hkbFootIkDriverInfo::Leg, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbFootIkDriverInfo::Leg>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkbFootIkDriverInfo::Leg, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbFootIkDriverInfo::Leg>::~hkArrayBase();
template void hkArrayBase<hkbFootIkDriverInfo::Leg>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbFootIkDriverInfo::Leg>::clear();
template void hkArray<hkbFootIkDriverInfo::Leg, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbFootIkDriverInfo::Leg>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbFootIkDriverInfo::Leg(a0); }
#pragma inline_depth()
