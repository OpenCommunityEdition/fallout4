// The inline functions and templates of headers that the original's compiler wrote out for CombatTunnelPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatPathController;
class __declspec(dllexport) CombatEvent;
class __declspec(dllexport) CombatPathTeleportEvent;
class __declspec(dllexport) CombatTunnelPathController;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) BGSMaterialType;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) CombatPathingRequest;

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combattunnelpath.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"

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

template struct EmitConversion<CombatPtr, CombatTunnelPathController *>;
template CombatDelegate<void (CombatPathStartedEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController, void, CombatPathStartedEvent const &>::CreateDelegate<&CombatTunnelPathController::ProcessEvent>(CombatTunnelPathController *);
template CombatDelegate<void (CombatPathTeleportEvent const &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController, void, CombatPathTeleportEvent const &>::CreateDelegate<&CombatTunnelPathController::ProcessEvent>(CombatTunnelPathController *);
template void CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController, void, CombatPathStartedEvent const &>::EvaluateFunction<&CombatTunnelPathController::ProcessEvent>(CombatPtr const &, CombatPathStartedEvent const &);
template void CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController, void, CombatPathTeleportEvent const &>::EvaluateFunction<&CombatTunnelPathController::ProcessEvent>(CombatPtr const &, CombatPathTeleportEvent const &);
template CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController, void, CombatPathStartedEvent const &> CombatDelegateUtilities::GetDelegateFactory<CombatTunnelPathController, void, CombatPathStartedEvent const &>(void (CombatTunnelPathController::*)(CombatPathStartedEvent const &));
template CombatDelegateUtilities::CombatDelegateFactory1<CombatTunnelPathController, void, CombatPathTeleportEvent const &> CombatDelegateUtilities::GetDelegateFactory<CombatTunnelPathController, void, CombatPathTeleportEvent const &>(void (CombatTunnelPathController::*)(CombatPathTeleportEvent const &));
template unsigned int CombatEventUtilities::GetEventID<CombatPathStartedEvent>();
template unsigned int CombatEventUtilities::GetEventID<CombatPathTeleportEvent>();
template AITimer * CombatBehaviorStack::GetObjectA<AITimer>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<AITimer>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<AITimer>();
template AITimer CombatBlackboard::GetValue<AITimer>(CombatBlackboardKey<AITimer> const &) const;
template void CombatBlackboardUtilities::LoadObject<AITimer>(BGSLoadGameBuffer *, AITimer &);
template bool CombatBlackboardUtilities::MergeObjects<AITimer>(AITimer &, AITimer const &);
template void CombatEventSource::Register<CombatPathStartedEvent>(CombatDelegate<void (CombatPathStartedEvent const &)> const &);
template void CombatEventSource::Register<CombatPathTeleportEvent>(CombatDelegate<void (CombatPathTeleportEvent const &)> const &);
template void CombatBlackboardUtilities::SaveObject<AITimer>(BGSSaveGameBuffer *, AITimer &);
template void CombatBlackboard::Set<AITimer>(CombatBlackboardKey<AITimer> const &, AITimer const &);
template void CombatBlackboard::Set<AITimer, float>(CombatBlackboardKey<AITimer> const &, float const &);
template void CombatEventSource::Unregister<CombatPathStartedEvent>(CombatPtr const &);
template void CombatEventSource::Unregister<CombatPathTeleportEvent>(CombatPtr const &);
template AutoRegisterCombatObject<CombatTunnelPathController>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatTunnelPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>::BSTDerivedCreator();
template CombatBlackboardKey<AITimer>::CombatBlackboardKey(char const *);
template CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::CombatBlackboardMember(char const *);
template CombatDelegate<void (CombatPathTeleportEvent const &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatPathTeleportEvent const &));
template AutoRegisterCombatObject<CombatTunnelPathController>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatTunnelPathController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>::~BSTDerivedCreator();
template CombatBlackboardKey<AITimer>::~CombatBlackboardKey();
template CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::~CombatBlackboardMember();
template bool BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template MovementMessage * BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::CreateObject(void *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::CreateObject(void *) const;
template void BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::DestroyObject(void *) const;
template struct Emit<const BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> & (BSPathingNode::*)() const, &BSPathingNode::GetActionAtNode>;
template unsigned int CombatPathMovementMessageEvent<CombatPathTeleportEvent>::GetClassType();
template unsigned int CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::GetObjectSize() const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::LoadObject(BGSLoadGameBuffer *, void *) const;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::MergeObjects(void *, void const *) const;
template unsigned int CombatEventT<CombatPathTeleportEvent>::QEventID();
template struct Emit<const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & (CombatPathStartedEvent::*)() const, &CombatPathStartedEvent::QPath>;
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::SaveObject(BGSSaveGameBuffer *, void *) const;

#ifdef BETAVERSION
template void CombatBlackboardUtilities::DisplayDebugText<AITimer>(CombatDebugText const &, AITimer const &);
template void CombatBlackboardMember<CombatBlackboardMemberBase, AITimer>::DisplayDebugText(CombatDebugText const &, void *) const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, bool a0) { ::new (p) ActionInput::Data(a0); }
#pragma inline_depth()
