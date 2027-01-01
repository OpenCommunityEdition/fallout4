// The inline functions and templates of headers that the original's compiler wrote out for hclObjectSpaceSkinPOperatorReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclObjectSpaceSkinPOperator;
#ifdef BETAVERSION
class __declspec(dllexport) hclObjectSpaceDeformer;
class __declspec(dllexport) hclOperator;
class __declspec(dllexport) hclObjectSpaceSkinOperator;
#endif

#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinpoperator.h"
#ifdef BETAVERSION
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinoperator.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::FourBlendEntryBlock>(hclObjectSpaceDeformer::FourBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockP>(hclObjectSpaceDeformer::LocalBlockP *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::LocalBlockUnpackedP>(hclObjectSpaceDeformer::LocalBlockUnpackedP *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::OneBlendEntryBlock>(hclObjectSpaceDeformer::OneBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::ThreeBlendEntryBlock>(hclObjectSpaceDeformer::ThreeBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclObjectSpaceDeformer::TwoBlendEntryBlock>(hclObjectSpaceDeformer::TwoBlendEntryBlock *, int, hkTrait::TraitBool<0>);
template hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hclOperatorType, unsigned int>::hkEnum();
template hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::~hkArrayBase();
template hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::~hkArrayBase();
template void hkEnum<hclOperatorType, unsigned int>::operator=(hclOperatorType);
template void hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::clear();
template void hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::clear();
template void hkArray<hclObjectSpaceDeformer::FourBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::OneBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::ThreeBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclObjectSpaceDeformer::TwoBlendEntryBlock, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclObjectSpaceDeformer::FourBlendEntryBlock>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::OneBlendEntryBlock>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::ThreeBlendEntryBlock>::getCapacity() const;
template int hkArrayBase<hclObjectSpaceDeformer::TwoBlendEntryBlock>::getCapacity() const;
#endif
