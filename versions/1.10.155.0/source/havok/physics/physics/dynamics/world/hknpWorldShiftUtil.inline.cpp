// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldShiftUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template struct Emit<hkArray<hkAabb16, hkContainerHeapAllocator> & (hknpBodyManager::*)(), &hknpBodyManager::accessPreviousAabbs>;
