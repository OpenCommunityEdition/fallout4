// The inline functions and templates of headers that the original's compiler wrote out for CombatTunnelPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatEvent;
class __declspec(dllexport) CombatPathTeleportEvent;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) bhkCharacterController;

#include "bshavok/bhkcharactercontroller.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathingsolution.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatptr.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int CombatEventUtilities::GetEventID<CombatPathStartedEvent>();
template unsigned int CombatEventUtilities::GetEventID<CombatPathTeleportEvent>();
template AITimer * CombatBehaviorStack::GetObjectA<AITimer>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<AITimer>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<AITimer>();
template void CombatBlackboardUtilities::LoadObject<AITimer>(BGSLoadGameBuffer *, AITimer &);
template struct Emit<bool (*)(AITimer &, const AITimer &), &CombatBlackboardUtilities::MergeObjects<class AITimer>>;
template void CombatBlackboardUtilities::SaveObject<AITimer>(BGSSaveGameBuffer *, AITimer &);
template void CombatEventSource::Unregister<CombatPathStartedEvent>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatPathTeleportEvent>(CombatPtr const &);
template CombatBlackboardKey<AITimer>::CombatBlackboardKey(char const *);
template CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::CombatBlackboardMember(char const *);
template CombatDelegate<void (CombatPathTeleportEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatPathTeleportEvent const &));
template CombatBlackboardKey<AITimer>::~CombatBlackboardKey();
template CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::~CombatBlackboardMember();
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::CreateObject(void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::DestroyObject(void *) const;
template unsigned int CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::GetObjectSize() const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::MergeObjects(void *, void const *) const;
template unsigned int CombatEventT<CombatPathTeleportEvent>::QEventID();
template struct Emit<const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & (CombatPathStartedEvent::*)() const, &CombatPathStartedEvent::QPath>;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::SaveObject(BGSSaveGameBuffer *, void *) const;
