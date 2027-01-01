// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorMovementRequest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatMovementRequest;
class __declspec(dllexport) BGSLoadGameBuffer;
class __declspec(dllexport) CombatBlackboard;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatMovementRequestFollowActor;
class __declspec(dllexport) CombatBlackboardMemberBase;
class __declspec(dllexport) CombatStaticBlackboardMemberBase;
class __declspec(dllexport) CombatPath;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormovementrequest.h"
#include "game/ai/combat/combatbehaviorresource.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatptr.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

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

template struct EmitConversion<CombatPtr, CombatBehaviorWaitForMovementRequest *>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>, bool>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>, bool>;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextMovementRequest>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMovementRequest>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorWaitForMovementRequest>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextMovementRequest>();
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>(bool (CombatBehaviorContextMovementRequest::*)());
template CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>> CombatBehaviorTree::CreateExpression<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>(bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorMovementRequest>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorWaitForMovementRequest>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorAcquireResource>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextMovementRequest>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorMovementRequest>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorWaitForMovementRequest>();
template CombatBehaviorTreeNode * CombatBehaviorTree::EvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>> const &);
template unsigned int Find<CombatStaticBlackboardMemberBase const *, bool (CombatBlackboardMemberBase const *, BSFixedString const &), BSTArrayHeapAllocator, BSFixedString>(BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, bool (&)(CombatBlackboardMemberBase const *, BSFixedString const &));
template CombatBehaviorContextMovementRequest * CombatBehaviorController::GetClass<CombatBehaviorContextMovementRequest>();
template struct Emit<CombatBlackboard * (*)(), &CombatBehaviorController::GetClass<class CombatBlackboard>>;
template unsigned int CombatEventUtilities::GetEventID<CombatMovementRequestEvent const>();
template CombatBehaviorAcquireResource * CombatBehaviorStack::GetObjectA<CombatBehaviorAcquireResource>(unsigned int) const;
template CombatBehaviorContextMovementRequest * CombatBehaviorStack::GetObjectA<CombatBehaviorContextMovementRequest>(unsigned int) const;
template CombatBehaviorContextMovementRequest * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextMovementRequest>() const;
template CombatBehaviorContextMovementRequest * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextMovementRequest>() const;
template CombatBehaviorMovementRequest * CombatBehaviorStack::GetObjectA<CombatBehaviorMovementRequest>(unsigned int) const;
template CombatBehaviorWaitForMovementRequest * CombatBehaviorStack::GetObjectA<CombatBehaviorWaitForMovementRequest>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAcquireResource>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAcquireResource>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextMovementRequest>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextMovementRequest>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorMovementRequest>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorMovementRequest>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorWaitForMovementRequest>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorWaitForMovementRequest>();
template void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatMovementRequest>(BGSLoadGameBuffer *, NiPointer<CombatMovementRequest> &);
template void CombatEventSource::Register<CombatMovementRequestEvent const>(CombatDelegate<void (CombatMovementRequestEvent const &)> const &);
template void CombatEventSource::Unregister<CombatMovementRequestEvent const>(CombatPtr const &);
template AutoRegisterCombatObject<CombatMovementRequestFollowActor>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>::BSTDerivedCreator();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextMovementRequest>::CombatBehaviorContext();
template CombatBehaviorContextChild<CombatBehaviorContextMovementRequest, CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>>::CombatBehaviorContextChild();
template CombatBehaviorEventSink<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent const>::CombatBehaviorEventSink();
template CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>::CombatBehaviorExpression(CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()> const &);
template CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>::CombatBehaviorMemberFunc1(bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *const &);
template CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>::CombatBehaviorMemberFunc(bool (CombatBehaviorContextMovementRequest::*)());
template CombatBehaviorStaticBlackboard<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>> const &, bool);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>>>::CombatBehaviorTreeNodeEvaluateFunction(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>> const &);
template CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>::CombatBehaviorTreeNodeObject2(BSFixedString const &, CombatBehaviorResource::PRIORITY const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::CombatBehaviorWaitForEventBase(CombatFlagsT<int>);
template CombatDelegate<void (CombatMovementRequestEvent const &)>::CombatDelegate(CombatBehaviorThread *, void const *, void (*)(CombatPtr const &, CombatMovementRequestEvent const &));
template CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template NiPointer<CombatPath>::NiPointer(CombatPath *);
template AutoRegisterCombatObject<CombatMovementRequestFollowActor>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>::~BSTDerivedCreator();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template CombatBehaviorContext<CombatBehaviorContextMovementRequest>::~CombatBehaviorContext();
template CombatBehaviorContextChild<CombatBehaviorContextMovementRequest, CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>>::~CombatBehaviorContextChild();
template CombatBehaviorEventSink<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent const>::~CombatBehaviorEventSink();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>>>::~CombatBehaviorTreeNodeEvaluateFunction();
template CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>::~CombatBehaviorTreeNodeObject2();
template CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::~CombatBehaviorWaitForEventBase();
template CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::~CombatObjectT();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template NiPointer<CombatMovementRequest> & NiPointer<CombatMovementRequest>::operator=(NiPointer<CombatMovementRequest> const &);
template bool NiPointer<CombatMovementRequest>::operator==(NiPointer<CombatMovementRequest> const &) const;
template bool NiPointer<CombatMovementRequest>::operator!=(NiPointer<CombatMovementRequest> const &) const;
template CombatStaticBlackboardMemberBase const *const & BSTArray<CombatStaticBlackboardMemberBase const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void CombatBehaviorContext<CombatBehaviorContextMovementRequest>::Abort();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void CombatBehaviorContext<CombatBehaviorContextMovementRequest>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject2<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorMovementRequest>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorWaitForMovementRequest>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::Enter();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorEventSink<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent const>::EvalBehaviorFunction(CombatPtr const &, CombatMovementRequestEvent const &);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorContext<CombatBehaviorContextMovementRequest>::Fail();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>::GetBuffer() const;
template CombatBehaviorContextMovementRequest * CombatBehaviorContext<CombatBehaviorContextMovementRequest>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::GetClassType();
template CombatBehaviorContextMovementRequest * CombatBehaviorContext<CombatBehaviorContextMovementRequest>::GetContext();
template CombatBehaviorContextMovementRequest * CombatBehaviorContextChild<CombatBehaviorContextMovementRequest, CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>>::GetContext() const;
template CombatBehaviorContextMovementRequest * CombatBehaviorContextChild<CombatBehaviorContextMovementRequest, CombatBehaviorAction>::GetContext() const;
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorContextMovementRequest>::GetObjectExtraSize();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::GetType() const;
template void CombatBehaviorContext<CombatBehaviorContextMovementRequest>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::ProcessEvent(CombatMovementRequestEvent const &);
template unsigned int CombatEventT<CombatMovementRequestEvent>::QEventID();
template bool CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::QFlag(int) const;
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>>::QInstance();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>::QMemberSize() const;
template struct Emit<const NiPointer<CombatMovementRequest> & (CombatBehaviorContextMovementRequest::*)() const, &CombatBehaviorContextMovementRequest::QRequest>;
template struct Emit<const NiPointer<CombatMovementRequest> & (CombatMovementRequestEvent::*)() const, &CombatMovementRequestEvent::QRequest>;
template void CombatBehaviorContext<CombatBehaviorContextMovementRequest>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMovementRequest, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::SetFlag(int, bool);
template void CombatBehaviorContext<CombatBehaviorContextMovementRequest>::Update();
template void CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMovementRequest, bool (CombatBehaviorContextMovementRequest::*)()>>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForMovementRequest, CombatMovementRequestEvent>::Update();
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBlackboard, bool (CombatBlackboard::*)(CombatBlackboardFlag const *) const, CombatBlackboardFlag *>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMovementRequest>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireResource>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForMovementRequest>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
#endif
