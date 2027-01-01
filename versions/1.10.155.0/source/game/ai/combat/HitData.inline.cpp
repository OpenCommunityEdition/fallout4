// The inline functions and templates of headers that the original's compiler wrote out for HitData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Projectile;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) TESObjectARMO;
class __declspec(dllexport) TrapData;
class __declspec(dllexport) CombatGroup;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) HitData;

#include "bscore/bstarray.h"
#include "bscore/bsweightedrandom.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/combat/projectile.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/havok/testraplistener.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template BSWeightedRandom<BGSBodyPart *, 26>::BSWeightedRandom();
template BSWeightedRandom<BGSBodyPart *, 26>::~BSWeightedRandom();
template bool BSWeightedRandom<BGSBodyPart *, 26>::AddWeightedResult(BGSBodyPart *, unsigned int);
