// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedGun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorStance;
class __declspec(dllexport) CombatBehaviorGunReloadBehindCover;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) CombatTargetPtrProxy;
class __declspec(dllexport) CombatTargetPtr;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatAimController;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatAnimatedPath;
class __declspec(dllexport) CombatState;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) CombatAnimationEvent;
class __declspec(dllexport) Actor;
class __declspec(dllexport) CombatProjectileAimController;
class __declspec(dllexport) CombatBehaviorResource;
class __declspec(dllexport) CombatMovementAnimation;
class __declspec(dllexport) CombatBehaviorContextGun;
class __declspec(dllexport) CombatController;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatanimation.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorequip.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorrangedgun.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actordefshared.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>, unsigned int>;
template struct EmitConversion<CombatPtr, CombatBehaviorGunReload *>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>, bool>;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddRandomNode<CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(char const *, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<IndexChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextGun>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextGun, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunBurstFire>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunFire>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunFireCharge>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunReload>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunReloadBehindCover>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunSuppressiveBurstFire>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunSuppressiveFire>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorGunSuppressiveFireCharge>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextGun, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>> CombatBehaviorTree::CreateExpression<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>(CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>(bool (CombatBehaviorContextGun::*)() const);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<IndexChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGunBurstFire>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGunFire>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGunFireCharge>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGunReload>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGunReloadBehindCover>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGunSuppressiveBurstFire>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGunSuppressiveFire>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorGunSuppressiveFireCharge>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorChildSelector<IndexChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextGun>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGunBurstFire>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGunFire>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGunFireCharge>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGunReload>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGunReloadBehindCover>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGunSuppressiveBurstFire>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGunSuppressiveFire>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorGunSuppressiveFireCharge>();
template CombatBehaviorContextGun * CombatBehaviorController::GetClass<CombatBehaviorContextGun>();
template unsigned int CombatEventUtilities::GetEventID<CombatAnimationEvent>();
template CombatBehaviorChildSelector<IndexChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorChildSelector<IndexChildSelector>>(unsigned int) const;
template CombatBehaviorLoopFallbackSelector<NextChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorLoopFallbackSelector<NextChildSelector>>(unsigned int) const;
template CombatBehaviorContextGun * CombatBehaviorStack::GetObjectA<CombatBehaviorContextGun>(unsigned int) const;
template CombatBehaviorContextGun * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextGun>() const;
template CombatBehaviorContextGun * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextGun>() const;
template CombatBehaviorGunBurstFire * CombatBehaviorStack::GetObjectA<CombatBehaviorGunBurstFire>(unsigned int) const;
template CombatBehaviorGunFire * CombatBehaviorStack::GetObjectA<CombatBehaviorGunFire>(unsigned int) const;
template CombatBehaviorGunFireCharge * CombatBehaviorStack::GetObjectA<CombatBehaviorGunFireCharge>(unsigned int) const;
template CombatBehaviorGunReload * CombatBehaviorStack::GetObjectA<CombatBehaviorGunReload>(unsigned int) const;
template CombatBehaviorGunReloadBehindCover * CombatBehaviorStack::GetObjectA<CombatBehaviorGunReloadBehindCover>(unsigned int) const;
template CombatBehaviorGunSuppressiveBurstFire * CombatBehaviorStack::GetObjectA<CombatBehaviorGunSuppressiveBurstFire>(unsigned int) const;
template CombatBehaviorGunSuppressiveFire * CombatBehaviorStack::GetObjectA<CombatBehaviorGunSuppressiveFire>(unsigned int) const;
template CombatBehaviorGunSuppressiveFireCharge * CombatBehaviorStack::GetObjectA<CombatBehaviorGunSuppressiveFireCharge>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChildSelector<IndexChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChildSelector<IndexChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextGun>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextGun>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGunBurstFire>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGunBurstFire>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGunFire>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGunFire>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGunFireCharge>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGunFireCharge>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGunReload>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGunReload>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGunReloadBehindCover>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGunReloadBehindCover>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGunSuppressiveBurstFire>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGunSuppressiveBurstFire>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGunSuppressiveFire>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGunSuppressiveFire>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorGunSuppressiveFireCharge>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorGunSuppressiveFireCharge>();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatProjectileAimController>(BGSLoadGameBuffer *, CombatProjectileAimController *&);
template void CombatEventSource::Register<CombatAnimationEvent>(CombatDelegate<void (CombatAnimationEvent &)> const &);
template void CombatEventSource::Unregister<CombatAnimationEvent>(CombatPtr const &);
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextGun>::CombatBehaviorContext();
template CombatBehaviorEventSink<CombatBehaviorGunReload, CombatAnimationEvent>::CombatBehaviorEventSink();
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>::CombatBehaviorExpression(CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const> const &);
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::CombatBehaviorFunc1(bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &);
template CombatBehaviorLoopFallbackSelector<NextChildSelector>::CombatBehaviorLoopFallbackSelector();
template CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>::CombatBehaviorMemberFunc(CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const);
template CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>::CombatBehaviorMemberFunc(bool (CombatBehaviorContextGun::*)() const);
template CombatBehaviorStaticBlackboard<CombatBehaviorContextGun, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>> const &, bool);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>> const &, bool);
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGun, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::CombatBehaviorTreeCreateContextNode1(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>> const &);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunBurstFire>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunFire>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunFireCharge>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunReload>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunReloadBehindCover>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveBurstFire>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFire>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFireCharge>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatDelegate<void (CombatAnimationEvent &)>::CombatDelegate(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatAnimationEvent &));
template CombatHandlePtrProxy<Actor>::CombatHandlePtrProxy(CombatHandlePtrProxy<Actor> const &);
template CombatHandlePtrProxy<Actor>::CombatHandlePtrProxy(Actor *);
template CombatHandlePtrProxy<TESObjectREFR>::CombatHandlePtrProxy(CombatHandlePtrProxy<TESObjectREFR> const &);
template CombatHandlePtrProxy<TESObjectREFR>::CombatHandlePtrProxy(TESObjectREFR *);
template CombatHandlePtrProxy<TESObjectREFR>::CombatHandlePtrProxy(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template NiPointer<CombatBehaviorResource>::NiPointer();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextGun>::~CombatBehaviorContext();
template CombatBehaviorEventSink<CombatBehaviorGunReload, CombatAnimationEvent>::~CombatBehaviorEventSink();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextGun, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGun, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::~CombatBehaviorTreeCreateContextNode1();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunBurstFire>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunFire>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunFireCharge>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunReload>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunReloadBehindCover>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveBurstFire>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFire>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFireCharge>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatHandlePtr<TESObjectREFR>::~CombatHandlePtr();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template NiPointer<CombatBehaviorResource>::~NiPointer();
template Actor * CombatHandlePtrProxy<Actor>::operator->() const;
template CombatBehaviorResource * NiPointer<CombatBehaviorResource>::operator->() const;
template TESObjectREFR & CombatHandlePtr<TESObjectREFR>::operator*() const;
template Actor & CombatHandlePtrProxy<Actor>::operator*() const;
template void CombatBehaviorContext<CombatBehaviorContextGun>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void CombatBehaviorChildSelector<IndexChildSelector>::Enter();
template void CombatBehaviorContext<CombatBehaviorContextGun>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextGun, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (CombatBehaviorEquipContext::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGunBurstFire>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGunFire>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGunFireCharge>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGunReload>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGunReloadBehindCover>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveBurstFire>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFire>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFireCharge>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorEventSink<CombatBehaviorGunReload, CombatAnimationEvent>::EvalBehaviorFunction(CombatPtr const &, CombatAnimationEvent &);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextGun>::Fail();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>::GetBuffer() const;
template CombatBehaviorContextGun * CombatBehaviorContext<CombatBehaviorContextGun>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::GetClassType();
template CombatBehaviorContextGun * CombatBehaviorContext<CombatBehaviorContextGun>::GetContext();
template CombatBehaviorContextGun * CombatBehaviorContextChild<CombatBehaviorContextGun, CombatBehaviorAction>::GetContext() const;
template BSTTuple<unsigned int, CombatBehaviorThread *> const & BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::GetLast() const;
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorContextGun>::GetObjectExtraSize();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const>>>::GetValue() const;
template void CombatBehaviorChildSelector<IndexChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorContext<CombatBehaviorContextGun>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template unsigned int CombatEventT<CombatAnimationEvent>::QEventID();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>>::QInstance();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>::QMemberSize() const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatController::*)() const, &CombatController::QTargetHandle>;
template struct Emit<const BGSObjectInstanceT<TESObjectWEAP> & (CombatBehaviorContextGun::*)() const, &CombatBehaviorContextGun::QWeapon>;
template void NiPointer<CombatBehaviorResource>::Release(CombatBehaviorResource *);
template void CombatBehaviorChildSelector<IndexChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorContext<CombatBehaviorContextGun>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextGun, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatBehaviorLoopFallbackSelector<NextChildSelector>::Update();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorChildSelector<IndexChildSelector>::Validate(CombatBehaviorTreeNode const *);
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, bool (CombatBehaviorContextGun::*)() const>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReloadBehindCover>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunBurstFire>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunReload>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveBurstFire>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFire>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template struct Emit<AITimeStamp (CombatState::*)(), &CombatState::GetLastAttackTimeStamp>;
template struct Emit<bool (CombatState::*)() const, &CombatState::QTarget360LOS>;
template struct Emit<bool (CombatState::*)() const, &CombatState::QTargetConfirmed>;
template struct Emit<bool (CombatState::*)() const, &CombatState::QTargetLOS>;
template struct Emit<AITimeStamp (CombatState::*)() const, &CombatState::QTargetLastObstructedTimeStamp>;
#endif
