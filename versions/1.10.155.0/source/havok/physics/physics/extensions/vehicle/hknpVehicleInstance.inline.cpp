// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>(hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, int, hkTrait::TraitBool<0>);
template hknpVehicleWheelCollide::CollisionDetectionWheelOutput * hkAllocateStack<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>(int, char const *);
template void hkDeallocateStack<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>(hknpVehicleWheelCollide::CollisionDetectionWheelOutput *, int);
template hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpVehicleInstance::WheelInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkBool, hkContainerHeapAllocator>::hkArray(hkBool *, int, int);
template hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::hkArrayBase();
template hkArrayBase<hknpVehicleInstance::WheelInfo>::hkArrayBase();
template hkArrayBase<hkBool>::hkArrayBase(hkBool *, int, int);
template hkInplaceArray<float, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkBool, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::hkLocalArray(int);
template hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::~hkArrayBase();
template hkInplaceArray<float, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkBool, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::~hkLocalArray();
template void hkEnum<hkpVelocityAccumulator::hkpAccumulatorContext, unsigned char>::operator=(hkpVelocityAccumulator::hkpAccumulatorContext);
template void hkEnum<hkpVelocityAccumulator::hkpAccumulatorType, unsigned char>::operator=(hkpVelocityAccumulator::hkpAccumulatorType);
template hknpVehicleInstance::WheelInfo & hkArrayBase<hknpVehicleInstance::WheelInfo>::operator[](int);
template void hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hknpVehicleInstance::WheelInfo>::_reserve(hkMemoryAllocator &, int);
template hknpVehicleWheelCollide::CollisionDetectionWheelOutput * hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::begin();
template void hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::clear();
template void hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::getCapacity() const;
template int hkArrayBase<hknpVehicleInstance::WheelInfo>::getSize() const;
template hkBool hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::wasReallocated() const;
