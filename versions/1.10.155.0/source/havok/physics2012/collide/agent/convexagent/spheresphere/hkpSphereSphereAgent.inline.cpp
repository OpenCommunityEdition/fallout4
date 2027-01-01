// The inline functions and templates of headers that the original's compiler wrote out for hkpSphereSphereAgent.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpSphereSphereAgent;
class __declspec(dllexport) hkpProcessCollisionOutput;
class __declspec(dllexport) hkContactPoint;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
