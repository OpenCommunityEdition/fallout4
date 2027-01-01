// The inline functions and templates of headers that the original's compiler wrote out for hkpVehicleFrictionReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpVehicleFrictionDescription;
struct __declspec(dllexport) hkpVehicleFrictionStatus;

#include <new>
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h"

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkpVehicleFrictionStatus::AxisStatus(a0); }
void EmitCall2(void *p) { ::new (p) hkpVehicleFrictionStatus::AxisStatus(); }
#pragma inline_depth()
