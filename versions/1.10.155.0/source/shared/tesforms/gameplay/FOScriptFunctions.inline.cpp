// The inline functions and templates of headers that the original's compiler wrote out for FOScriptFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatUtilities;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSProjectile;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsattachtechniques.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/hitdata.h"
#include "game/magic/magiccaster.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template SpellItem * BSBetaDyncast<SpellItem *, TESForm *>(TESForm *);
template TESNPC * BSBetaDyncast<TESNPC *, TESForm *>(TESForm *);
template struct Emit<bool (HitData::*)(HitData::Flag) const, &HitData::IsFlagSet>;
template struct Emit<SpellItem * (HitData::*)() const, &HitData::QCriticalEffect>;
