// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleDefaultAerodynamics.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpVehicleAerodynamics;

#include "havok/physics/physics/extensions/vehicle/aerodynamics/hknpvehicleaerodynamics.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
#endif
