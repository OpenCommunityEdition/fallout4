// The inline functions and templates of headers that the original's compiler wrote out for hclSimClothDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSimClothData;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothpose.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/cloth/cloth/action/hclaction.h"

template void hkArrayUtil::destruct<hclConstraintSet const *>(hclConstraintSet const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclSimClothPose const *>(hclSimClothPose const **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclSimClothData::CollidablePinchingData>(hclSimClothData::CollidablePinchingData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclSimClothData::ParticleData>(hclSimClothData::ParticleData *, int, hkTrait::TraitBool<0>);
template hkArray<hclCollidable const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclConstraintSet const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclSimClothPose const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclSimClothData::CollidablePinchingData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hclSimClothData::ParticleData, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclCollidable const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclConstraintSet const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclSimClothPose const *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclSimClothData::CollidablePinchingData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hclSimClothData::ParticleData>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hclConstraintSet const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclSimClothPose const *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclSimClothData::CollidablePinchingData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclSimClothData::ParticleData, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclConstraintSet const *>::~hkArrayBase();
template hkArrayBase<hclSimClothPose const *>::~hkArrayBase();
template hkArrayBase<hclSimClothData::CollidablePinchingData>::~hkArrayBase();
template hkArrayBase<hclSimClothData::ParticleData>::~hkArrayBase();
template void hkArrayBase<hclConstraintSet const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSimClothPose const *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSimClothData::CollidablePinchingData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSimClothData::ParticleData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclConstraintSet const *>::clear();
template void hkArrayBase<hclSimClothPose const *>::clear();
template void hkArrayBase<hclSimClothData::CollidablePinchingData>::clear();
template void hkArrayBase<hclSimClothData::ParticleData>::clear();
template void hkArray<hclConstraintSet const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclSimClothPose const *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclSimClothData::CollidablePinchingData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclSimClothData::ParticleData, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclConstraintSet const *>::getCapacity() const;
template int hkArrayBase<hclSimClothPose const *>::getCapacity() const;
template int hkArrayBase<hclSimClothData::CollidablePinchingData>::getCapacity() const;
template int hkArrayBase<hclSimClothData::ParticleData>::getCapacity() const;

template hkArray<hclAction const *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hclAction const *>::hkArrayBase(hkFinishLoadedObjectFlag);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hclSimClothData::CollidableTransformMap(a0); }
void EmitCall2(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hclSimClothData::LandscapeCollisionData(a0); }
void EmitCall3(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hclSimClothData::OverridableSimulationInfo(a0); }
void EmitCall4(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hclSimClothData::ParticleData(a0); }
void EmitCall5(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hclSimClothData::TransferMotionData(a0); }
#pragma inline_depth()
