// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleInstance.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpVehicleFrictionStatus;
class __declspec(dllexport) hknpVehicleInstance;
struct __declspec(dllexport) hkpVehicleFrictionSolverAxleParams;
class __declspec(dllexport) hkContactPoint;
class __declspec(dllexport) hkpVelocityAccumulator;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefrictionsolver.h"
#include "havok/physics/physics/extensions/actions/hknpactionmanager.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/physics/physics/extensions/vehicle/wheelcollide/hknpvehiclewheelcollide.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/actions/hknpactionmanager.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::construct<hknpVehicleInstance::WheelInfo>(hknpVehicleInstance::WheelInfo *, int, hkTrait::TraitBool<0>);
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
template void hkArrayBase<hknpVehicleInstance::WheelInfo>::_setSize(hkMemoryAllocator &, int);
template hknpVehicleWheelCollide::CollisionDetectionWheelOutput * hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::begin();
template void hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::clear();
template void hkArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::getCapacity() const;
template int hkArrayBase<hknpVehicleInstance::WheelInfo>::getSize() const;
template struct Emit<void (hkpVehicleFrictionStatus::AxisStatus::*)(), &hkpVehicleFrictionStatus::AxisStatus::init>;
template void hkArray<hknpVehicleInstance::WheelInfo, hkContainerHeapAllocator>::setSize(int);
template hkBool hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::wasReallocated() const;
template struct Emit<hknpWorld * (hknpActionManager::*)(), &hknpActionManager::getWorld>;
