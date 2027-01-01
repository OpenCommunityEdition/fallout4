// The inline functions and templates of headers that the original's compiler wrote out for HitData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Projectile;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) TESObjectARMO;
class __declspec(dllexport) TrapData;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) ActorValue;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsweightedrandom.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/combat/projectile.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/havok/testraplistener.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSWeightedRandom<BGSBodyPart *, 26>::BSWeightedRandom();
template BSWeightedRandom<BGSBodyPart *, 26>::~BSWeightedRandom();
template bool BSWeightedRandom<BGSBodyPart *, 26>::AddWeightedResult(BGSBodyPart *, unsigned int);
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (TrapData::*)(), &TrapData::QTrap>;
template struct Emit<void (HitData::*)(const TESAmmo *), &HitData::SetAmmo>;
template struct Emit<void (HitData::*)(float), &HitData::SetHealthDamage>;
template struct Emit<void (HitData::*)(const NiPoint3 &), &HitData::SetHitVelocity>;
template struct Emit<void (HitData::*)(STAGGER_MAGNITUDE), &HitData::SetStagger>;
template struct Emit<void (HitData::*)(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >), &HitData::SetTarget>;
template struct Emit<void (HitData::*)(float), &HitData::SetTargetedLimbDamage>;
template struct Emit<void (HitData::*)(float), &HitData::SetTotalDamage>;
