// The inline functions and templates of headers that the original's compiler wrote out for hkbCharacterStringDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCharacterStringData;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbcharacterstringdata.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkbCharacterStringData::FileNameMeshNamePair>(hkbCharacterStringData::FileNameMeshNamePair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbAssetBundleStringData>(hkbAssetBundleStringData *, int, hkTrait::TraitBool<0>);
template hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbAssetBundleStringData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::~hkArrayBase();
template hkArrayBase<hkbAssetBundleStringData>::~hkArrayBase();
template void hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbAssetBundleStringData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::clear();
template void hkArrayBase<hkbAssetBundleStringData>::clear();
template void hkArray<hkbCharacterStringData::FileNameMeshNamePair, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbCharacterStringData::FileNameMeshNamePair>::getCapacity() const;
template int hkArrayBase<hkbAssetBundleStringData>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbCharacterStringData::FileNameMeshNamePair(a0); }
#pragma inline_depth()
