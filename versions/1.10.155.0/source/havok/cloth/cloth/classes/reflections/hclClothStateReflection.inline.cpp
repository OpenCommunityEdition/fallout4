// The inline functions and templates of headers that the original's compiler wrote out for hclClothStateReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothState;
struct __declspec(dllexport) hclTransformSetUsage;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hclClothState::BufferAccess>(hclClothState::BufferAccess *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclClothState::TransformSetAccess>(hclClothState::TransformSetAccess *, int, hkTrait::TraitBool<0>);
template hkArray<hclClothState::BufferAccess, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclClothState::TransformSetAccess, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclClothState::BufferAccess>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclClothState::TransformSetAccess>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclTransformSetUsage::TransformTracker>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclClothState::BufferAccess, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclClothState::TransformSetAccess, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclClothState::BufferAccess>::~hkArrayBase();
template hkArrayBase<hclClothState::TransformSetAccess>::~hkArrayBase();
template void hkArrayBase<hclClothState::BufferAccess>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclClothState::TransformSetAccess>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclClothState::BufferAccess>::clear();
template void hkArrayBase<hclClothState::TransformSetAccess>::clear();
template void hkArray<hclClothState::BufferAccess, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclClothState::TransformSetAccess, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclClothState::BufferAccess>::getCapacity() const;
template int hkArrayBase<hclClothState::TransformSetAccess>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hclClothState::TransformSetAccess(a0); }
#pragma inline_depth()
