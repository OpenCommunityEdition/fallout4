// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleInstanceReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpAction;
class __declspec(dllexport) hknpUnaryAction;
class __declspec(dllexport) hknpVehicleInstance;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/actions/hknpaction.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

template void hkArrayUtil::destruct<hknpVehicleInstance::WheelInfo>(hknpVehicleInstance::WheelInfo *, int, hkTrait::TraitBool<0>);
template hkArray<hknpVehicleInstance::WheelInfo, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpVehicleInstance::WheelInfo>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hknpVehicleInstance::WheelInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpVehicleInstance::WheelInfo>::~hkArrayBase();
template void hkArrayBase<hknpVehicleInstance::WheelInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpVehicleInstance::WheelInfo>::clear();
template void hkArray<hknpVehicleInstance::WheelInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpVehicleInstance::WheelInfo>::getCapacity() const;
