// The inline functions and templates of headers that the original's compiler wrote out for GrenadeProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) Projectile;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/combat/projectile.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkBool hkEnum<hknpContactImpulseEvent::Status, unsigned char>::operator==(hknpContactImpulseEvent::Status) const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
