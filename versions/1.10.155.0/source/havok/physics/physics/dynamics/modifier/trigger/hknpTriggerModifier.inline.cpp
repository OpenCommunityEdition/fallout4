// The inline functions and templates of headers that the original's compiler wrote out for hknpTriggerModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpValidateTriggerEventCommand;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkEnum<hknpManifoldBase::ManifoldType, unsigned char>::operator=(hknpManifoldBase::ManifoldType);
template unsigned int hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char>::anyIsSet(unsigned char) const;
template hknpSolverInfo const * hkPadSpu<hknpSolverInfo const *>::val() const;
