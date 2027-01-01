// The inline functions and templates of headers that the original's compiler wrote out for hkpSimulation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkContactPoint;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/config/hkoptionalcomponent.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/common/base/types/physics/motionstate/hkmotionstate.h"
#include "havok/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
template hkAabbUint32 * hkAllocateStack<hkAabbUint32>(int, char const *);
template void hkDeallocateStack<hkAabbUint32>(hkAabbUint32 *, int);
template void hkMemUtil::memCpyOneAligned<32, 16>(void *, void const *);
#endif
