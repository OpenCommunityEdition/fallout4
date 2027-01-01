// The inline functions and templates of headers that the original's compiler wrote out for hkpSimulation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpSimulation;
class __declspec(dllexport) hkContactPointMaterial;
class __declspec(dllexport) hkContactPoint;
class __declspec(dllexport) hkpWorld;

#include <xmmintrin.h>
#include "havok/common/base/config/hkoptionalcomponent.h"
#include "havok/common/base/debugutil/memoryexceptiontestingutil/hkmemoryexceptiontestingutil.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpointmaterial.h"
#include "havok/common/base/types/physics/motionstate/hkmotionstate.h"
#include "havok/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
template hkAabbUint32 * hkAllocateStack<hkAabbUint32>(int, char const *);
template void hkDeallocateStack<hkAabbUint32>(hkAabbUint32 *, int);
template void hkMemUtil::memCpyOneAligned<32, 16>(void *, void const *);










template struct Emit<void (*)(const hkVector4f &, hkVector4f &), &hkVector4UtilImpl<float>::aSin>;
