// The inline functions and templates of headers that the original's compiler wrote out for CombatFormulas.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) CombatController;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BGSBodyPart;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSAttackData;
class __declspec(dllexport) EquippedWeaponData;
class __declspec(dllexport) AimModel;
class __declspec(dllexport) BGSAimModel;
class __declspec(dllexport) EquippedItem;
class __declspec(dllexport) EquippedWeapon;
class __declspec(dllexport) BGSExplosion;
class __declspec(dllexport) CombatState;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/aimmodel.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/objects/bgsaimmodel.h"
#include "shared/tesforms/objects/bgsexplosion.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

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

template struct EmitConversion<BGSObjectInstance, Actor *>;
template STAGGER_MAGNITUDE BSLimit<STAGGER_MAGNITUDE>(STAGGER_MAGNITUDE, STAGGER_MAGNITUDE, STAGGER_MAGNITUDE);
template NiPointer<BGSAttackData>::NiPointer(NiPointer<BGSAttackData> const &);
template NiPointer<BGSAttackData>::NiPointer(BGSAttackData *);
template struct EmitConversion<NiPointer<EquippedItemData>, EquippedItemData *>;
template BGSAttackData * NiPointer<BGSAttackData>::Acquire(BGSAttackData *);
template TESObjectWEAP::InstanceData const * BGSObjectInstanceT<TESObjectWEAP>::GetObjectInstanceData(BGSObjectInstanceT<TESObjectWEAP> const &);
template struct Emit<int (*)(int, int), &NiMax>;
template struct Emit<float (HitData::*)() const, &HitData::QPercentBlocked>;
template struct Emit<STAGGER_MAGNITUDE (HitData::*)() const, &HitData::QStagger>;
template struct Emit<float (HitData::*)() const, &HitData::QTotalDamage>;

#ifdef BETAVERSION
template struct Emit<bool (CombatState::*)() const, &CombatState::QTargetLost>;
#endif
