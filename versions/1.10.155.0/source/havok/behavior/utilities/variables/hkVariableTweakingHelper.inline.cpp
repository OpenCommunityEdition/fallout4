// The inline functions and templates of headers that the original's compiler wrote out for hkVariableTweakingHelper.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/utilities/variables/hkvariabletweakinghelper.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::BoolVariableInfo>(hkVariableTweakingHelper::BoolVariableInfo *, int, hkVariableTweakingHelper::BoolVariableInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::IntVariableInfo>(hkVariableTweakingHelper::IntVariableInfo *, int, hkVariableTweakingHelper::IntVariableInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::RealVariableInfo>(hkVariableTweakingHelper::RealVariableInfo *, int, hkVariableTweakingHelper::RealVariableInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkVariableTweakingHelper::Vector4VariableInfo>(hkVariableTweakingHelper::Vector4VariableInfo *, int, hkVariableTweakingHelper::Vector4VariableInfo const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVariableTweakingHelper::BoolVariableInfo>(hkVariableTweakingHelper::BoolVariableInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVariableTweakingHelper::IntVariableInfo>(hkVariableTweakingHelper::IntVariableInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVariableTweakingHelper::RealVariableInfo>(hkVariableTweakingHelper::RealVariableInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVariableTweakingHelper::Vector4VariableInfo>(hkVariableTweakingHelper::Vector4VariableInfo *, int, hkTrait::TraitBool<0>);
template hkVariableTweakingHelper::BoolVariableInfo const * hkAddByteOffsetConst<hkVariableTweakingHelper::BoolVariableInfo>(hkVariableTweakingHelper::BoolVariableInfo const *, __int64);
template hkVariableTweakingHelper::IntVariableInfo const * hkAddByteOffsetConst<hkVariableTweakingHelper::IntVariableInfo>(hkVariableTweakingHelper::IntVariableInfo const *, __int64);
template hkVariableTweakingHelper::RealVariableInfo const * hkAddByteOffsetConst<hkVariableTweakingHelper::RealVariableInfo>(hkVariableTweakingHelper::RealVariableInfo const *, __int64);
template hkVariableTweakingHelper::Vector4VariableInfo const * hkAddByteOffsetConst<hkVariableTweakingHelper::Vector4VariableInfo>(hkVariableTweakingHelper::Vector4VariableInfo const *, __int64);
template hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator>::hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator>();
template hkArray<hkVariableTweakingHelper::IntVariableInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkVariableTweakingHelper::IntVariableInfo, hkContainerHeapAllocator>::hkArray<hkVariableTweakingHelper::IntVariableInfo, hkContainerHeapAllocator>();
template hkArray<hkVariableTweakingHelper::RealVariableInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkVariableTweakingHelper::RealVariableInfo, hkContainerHeapAllocator>::hkArray<hkVariableTweakingHelper::RealVariableInfo, hkContainerHeapAllocator>();
template hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator>::hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>();
template hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>();
template hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>();
template hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>::hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>();
template hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator>::~hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator>();
template hkArray<hkVariableTweakingHelper::IntVariableInfo, hkContainerHeapAllocator>::~hkArray<hkVariableTweakingHelper::IntVariableInfo, hkContainerHeapAllocator>();
template hkArray<hkVariableTweakingHelper::RealVariableInfo, hkContainerHeapAllocator>::~hkArray<hkVariableTweakingHelper::RealVariableInfo, hkContainerHeapAllocator>();
template hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator>::~hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator>();
template hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::~hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>();
template hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::~hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>();
template hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::~hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>();
template hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>::~hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>();
template hkVariableTweakingHelper::BoolVariableInfo & hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::operator[](int);
template hkVariableTweakingHelper::IntVariableInfo & hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::operator[](int);
template hkVariableTweakingHelper::RealVariableInfo & hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::operator[](int);
template hkVariableTweakingHelper::Vector4VariableInfo & hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>::operator[](int);
template void hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::_pushBack(hkMemoryAllocator &, hkVariableTweakingHelper::BoolVariableInfo const &);
template void hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::_pushBack(hkMemoryAllocator &, hkVariableTweakingHelper::IntVariableInfo const &);
template void hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::_pushBack(hkMemoryAllocator &, hkVariableTweakingHelper::RealVariableInfo const &);
template void hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>::_pushBack(hkMemoryAllocator &, hkVariableTweakingHelper::Vector4VariableInfo const &);
template void hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::clear();
template void hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::clear();
template void hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::clear();
template void hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>::clear();
template void hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkVariableTweakingHelper::IntVariableInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkVariableTweakingHelper::RealVariableInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::getCapacity() const;
template int hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::getCapacity() const;
template int hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::getCapacity() const;
template int hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>::getCapacity() const;
template int hkArrayBase<hkVariableTweakingHelper::BoolVariableInfo>::getSize() const;
template int hkArrayBase<hkVariableTweakingHelper::IntVariableInfo>::getSize() const;
template int hkArrayBase<hkVariableTweakingHelper::RealVariableInfo>::getSize() const;
template int hkArrayBase<hkVariableTweakingHelper::Vector4VariableInfo>::getSize() const;
template void hkArray<hkVariableTweakingHelper::BoolVariableInfo, hkContainerHeapAllocator>::pushBack(hkVariableTweakingHelper::BoolVariableInfo const &);
template void hkArray<hkVariableTweakingHelper::IntVariableInfo, hkContainerHeapAllocator>::pushBack(hkVariableTweakingHelper::IntVariableInfo const &);
template void hkArray<hkVariableTweakingHelper::RealVariableInfo, hkContainerHeapAllocator>::pushBack(hkVariableTweakingHelper::RealVariableInfo const &);
template void hkArray<hkVariableTweakingHelper::Vector4VariableInfo, hkContainerHeapAllocator>::pushBack(hkVariableTweakingHelper::Vector4VariableInfo const &);
