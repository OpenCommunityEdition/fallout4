// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleDefaultAnalogDriverInput.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpVehicleDriverInput;
class __declspec(dllexport) hknpVehicleDriverInputAnalogStatus;
class __declspec(dllexport) hknpVehicleDriverInputStatus;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/default/hknpvehicledefaultanalogdriverinput.h"
#include "havok/physics/physics/extensions/vehicle/driverinput/hknpvehicledriverinput.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
