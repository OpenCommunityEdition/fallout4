// The inline functions and templates of headers that the original's compiler wrote out for GrenadeProjectile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) BGSProjectile;
class __declspec(dllexport) Projectile;

#include <new>
#include <xmmintrin.h>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcollisionfilter.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/solver/event/hknpsolverevents.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/world/tesobjectrefr.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
template hkBool hkEnum<hknpContactImpulseEvent::Status, unsigned char>::operator==(hknpContactImpulseEvent::Status) const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, TESObjectREFR * a0, CFilter a1, hknpBodyId a2, unsigned int a3, const NiPoint3A & a4, const NiPoint3A & a5) { ::new (p) Projectile::ImpactCreation(a0, a1, a2, a3, a4, a5); }
#pragma inline_depth()
