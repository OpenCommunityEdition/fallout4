// The inline functions and templates of headers that the original's compiler wrote out for FOScriptFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatUtilities;
class __declspec(dllexport) HitData;
class __declspec(dllexport) MagicCaster;
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSProjectile;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/hitdata.h"
#include "game/magic/magiccaster.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/objects/bgsprojectile.h"

template SpellItem * BSBetaDyncast<SpellItem *, TESForm *>(TESForm *);
template TESNPC * BSBetaDyncast<TESNPC *, TESForm *>(TESForm *);
