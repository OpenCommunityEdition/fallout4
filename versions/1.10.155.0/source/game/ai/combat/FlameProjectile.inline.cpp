// The inline functions and templates of headers that the original's compiler wrote out for FlameProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) FlameProjectile;
class __declspec(dllexport) NiPSysEmitter;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/combat/flameprojectile.h"
#include "gamebryo/corelibs/niparticle/nipsysemitter.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
