// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorRangedGun.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorStance;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) CombatTargetPtrProxy;
class __declspec(dllexport) CombatTargetPtr;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatAnimationEvent;
class __declspec(dllexport) CombatMovementAnimation;
class __declspec(dllexport) CombatProjectileAimController;
class __declspec(dllexport) CombatState;

#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatanimation.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actordefshared.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<IndexChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>> const &, bool);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>> CombatBehaviorTree::CreateExpression<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>(bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<IndexChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorChildSelector<IndexChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template unsigned int CombatEventUtilities::GetEventID<CombatAnimationEvent>();
template CombatBehaviorChildSelector<IndexChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorChildSelector<IndexChildSelector>>(unsigned int) const;
template CombatBehaviorLoopFallbackSelector<NextChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorLoopFallbackSelector<NextChildSelector>>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChildSelector<IndexChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChildSelector<IndexChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorLoopFallbackSelector<NextChildSelector>>();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatProjectileAimController>(BGSLoadGameBuffer *, CombatProjectileAimController *&);
template void CombatEventSource::Register<CombatAnimationEvent>(CombatDelegate<void (CombatAnimationEvent &)> const &);
template void CombatEventSource::Unregister<CombatAnimationEvent>(CombatPtr const &);
template CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>::CombatBehaviorExpression(CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>> const &);
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>::CombatBehaviorFunc1(bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>> const &);
template CombatBehaviorLoopFallbackSelector<NextChildSelector>::CombatBehaviorLoopFallbackSelector();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>> const &, bool);
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatDelegate<void (CombatAnimationEvent &)>::CombatDelegate(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatAnimationEvent &));
template CombatHandlePtrProxy<Actor>::CombatHandlePtrProxy(CombatHandlePtrProxy<Actor> const &);
template CombatHandlePtrProxy<Actor>::CombatHandlePtrProxy(Actor *);
template CombatHandlePtrProxy<TESObjectREFR>::CombatHandlePtrProxy(CombatHandlePtrProxy<TESObjectREFR> const &);
template CombatHandlePtrProxy<TESObjectREFR>::CombatHandlePtrProxy(TESObjectREFR *);
template CombatHandlePtrProxy<TESObjectREFR>::CombatHandlePtrProxy(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
template NiPointer<CombatBehaviorResource>::NiPointer();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatHandlePtr<TESObjectREFR>::~CombatHandlePtr();
template NiPointer<CombatBehaviorResource>::~NiPointer();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorChildSelector<IndexChildSelector>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::Exit(CombatBehaviorThread *) const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::GetClassType();
template BSTTuple<unsigned int, CombatBehaviorThread *> const & BSTArray<BSTTuple<unsigned int, CombatBehaviorThread *>, BSTArrayHeapAllocator>::GetLast() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoopFallbackSelector<NextChildSelector>>::GetType() const;
template unsigned int CombatEventT<CombatAnimationEvent>::QEventID();
template void NiPointer<CombatBehaviorResource>::Release(CombatBehaviorResource *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<IndexChildSelector>>::Update(CombatBehaviorThread *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor *), CombatBehaviorTree::CombatBehaviorAttacker>>>>>::Validate(CombatBehaviorTreeNode const *) const;
