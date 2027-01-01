// The inline functions and templates of headers that the original's compiler wrote out for hclSimClothInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclCollidable;
class __declspec(dllexport) hclPointContactPlanesShape;
class __declspec(dllexport) hclSimClothInstance;
class __declspec(dllexport) hclSimClothData;

#include "havok/cloth/cloth/collide/shape/pointcontactplanes/hclpointcontactplanesshape.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/havokenums.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisionconvexes.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisiontriangles.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

float (*phkMath_pow)(const float, const float) = &hkMath::pow;
template void hkArrayUtil::construct<hclSimClothInstance::ConstraintInstanceData>(hclSimClothInstance::ConstraintInstanceData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclCollidable *>(hclCollidable **, int, hclCollidable *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclCollidable *>(hclCollidable **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclSimClothInstance::ConstraintInstanceData>(hclSimClothInstance::ConstraintInstanceData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclActionSpuDispatchId>(hclActionSpuDispatchId *, int, hkTrait::TraitBool<0>);
template void hkDeallocate<hclCollidable>(hclCollidable *);
template hkArray<hclCollidable *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclSimClothInstance::ConstraintInstanceData, hkContainerHeapAllocator>::hkArray();
template hkArray<hclActionSpuDispatchId, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclCollidable *>::hkArrayBase();
template hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::hkArrayBase();
template hkArrayBase<hclActionSpuDispatchId>::hkArrayBase();
template hkArray<hclCollidable *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclSimClothInstance::ConstraintInstanceData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclActionSpuDispatchId, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclCollidable *>::~hkArrayBase();
template hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::~hkArrayBase();
template hkArrayBase<hclActionSpuDispatchId>::~hkArrayBase();
template hclCollidable *& hkArrayBase<hclCollidable *>::operator[](int);
template hclCollidable const *const & hkArrayBase<hclCollidable const *>::operator[](int) const;
template hclConstraintSet const *const & hkArrayBase<hclConstraintSet const *>::operator[](int) const;
template hclSimClothData::CollidablePinchingData const & hkArrayBase<hclSimClothData::CollidablePinchingData>::operator[](int) const;
template hclSimClothInstance::ConstraintInstanceData & hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::operator[](int);
template void hkArrayBase<hclCollidable *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclActionSpuDispatchId>::_clearAndDeallocate(hkMemoryAllocator &);
template hclSimClothInstance::ConstraintInstanceData & hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hclCollidable *>::_pushBack(hkMemoryAllocator &, hclCollidable *const &);
template hclSimClothData::ParticleData const * hkArrayBase<hclSimClothData::ParticleData>::begin() const;
template void hkArrayBase<hclCollidable *>::clear();
template void hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::clear();
template void hkArrayBase<hclActionSpuDispatchId>::clear();
template void hkArray<hclCollidable *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclSimClothInstance::ConstraintInstanceData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclActionSpuDispatchId, hkContainerHeapAllocator>::clearAndDeallocate();
template hclSimClothInstance::ConstraintInstanceData & hkArray<hclSimClothInstance::ConstraintInstanceData, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hclCollidable *>::getCapacity() const;
template int hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::getCapacity() const;
template int hkArrayBase<hclActionSpuDispatchId>::getCapacity() const;
template int hkArrayBase<hclConstraintSet const *>::getSize() const;
template int hkArrayBase<hclSimClothInstance::ConstraintInstanceData>::getSize() const;
template int hkArrayBase<hclSimClothData::ParticleData>::getSize() const;
template hkBool hkArrayBase<hclCollisionConvexes::Convex>::isEmpty() const;
template hkBool hkArrayBase<hclCollisionTriangles::Triangle>::isEmpty() const;
template void hkArray<hclCollidable *, hkContainerHeapAllocator>::pushBack(hclCollidable *const &);
