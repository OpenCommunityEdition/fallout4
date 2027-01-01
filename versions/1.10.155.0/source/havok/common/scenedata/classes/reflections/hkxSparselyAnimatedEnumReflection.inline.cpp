// The inline functions and templates of headers that the original's compiler wrote out for hkxSparselyAnimatedEnumReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxEnum;
class __declspec(dllexport) hkxSparselyAnimatedEnum;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/scenedata/attributes/hkxsparselyanimatedenum.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedenum.h"

template void hkArrayUtil::destruct<hkxEnum::Item>(hkxEnum::Item *, int, hkTrait::TraitBool<0>);
template hkArray<hkxEnum::Item, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkxEnum::Item>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkRefPtr<hkxEnum>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkxEnum::Item, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkxEnum::Item>::~hkArrayBase();
template hkRefPtr<hkxEnum>::~hkRefPtr();
template void hkArrayBase<hkxEnum::Item>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkxEnum::Item>::clear();
template void hkArray<hkxEnum::Item, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkxEnum::Item>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkxEnum::Item(a0); }
#pragma inline_depth()
