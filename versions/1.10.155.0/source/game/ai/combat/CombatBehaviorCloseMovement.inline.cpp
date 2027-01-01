// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorCloseMovement.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatApproachTargetPathController;
class __declspec(dllexport) CombatBehaviorMovementIdle;
class __declspec(dllexport) CombatPathingGoalPolicyRetreat;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorclosemovement.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatsharedpath.inl"
#include "game/ai/combat/combattargetmap.h"
#include "game/ai/combat/combattunnelpath.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nipoint3.h"
#endif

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

template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount> &&);
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>, unsigned int>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>, unsigned int>;
template struct EmitConversion<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>, bool>;
template struct EmitConversion<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>, bool>;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCircleDistant>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextCloseMovement>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFallbackToRanged>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMovementIdle>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorMovementIdle, float>(float const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>(CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>(CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPath * CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationActor const &, CombatFlagsT<__int64>);
template CombatPath * CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextCloseMovement>();
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>(bool (CombatBehaviorContextCloseMovement::*)() const);
template CombatPath * CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard, CombatPathDestinationActor>(Actor *, CombatPathingGoalPolicyFindTargetLocation const &, CombatPathingSearchPolicyStandard const &, CombatPathDestinationActor const &, CombatFlagsT<__int64>);
template CombatPath * CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyRetreat>(Actor *, CombatPathingGoalPolicyRetreat const &, CombatFlagsT<__int64>);
template CombatPath * CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>(Actor *, CombatPathingGoalPolicyRetreat const &, CombatPathingSearchPolicyStandard const &, CombatFlagsT<__int64>);
template CombatPath * CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(Actor *, CombatPathingGoalPolicyRetreat const &, CombatPathingSearchPolicyStandard const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorCircleDistant>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFallbackToRanged>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorMovementIdle, float>(float const &);
template void CombatBehaviorStack::Deallocate<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorCircleDistant>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorContextCloseMovement>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorFallbackToRanged>();
template void CombatBehaviorStack::Deallocate<CombatBehaviorMovementIdle>();
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> const>(CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> const *);
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyRetreat>();
template CombatBehaviorContextCloseMovement * CombatBehaviorController::GetClass<CombatBehaviorContextCloseMovement>();
template CombatPathingGoalPolicyRetreat * CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyRetreat>();
template CombatBehaviorChildSelector<ConditionalChildSelector> * CombatBehaviorStack::GetObjectA<CombatBehaviorChildSelector<ConditionalChildSelector>>(unsigned int) const;
template CombatBehaviorCircleDistant * CombatBehaviorStack::GetObjectA<CombatBehaviorCircleDistant>(unsigned int) const;
template CombatBehaviorContextCloseMovement * CombatBehaviorStack::GetObjectA<CombatBehaviorContextCloseMovement>(unsigned int) const;
template CombatBehaviorContextCloseMovement * CombatBehaviorStack::ObjectPtr::GetObjectA<CombatBehaviorContextCloseMovement>() const;
template CombatBehaviorContextCloseMovement * CombatBehaviorThread::ObjectPtr::GetObjectA<CombatBehaviorContextCloseMovement>() const;
template CombatBehaviorFallbackToRanged * CombatBehaviorStack::GetObjectA<CombatBehaviorFallbackToRanged>(unsigned int) const;
template CombatBehaviorMovementIdle * CombatBehaviorStack::GetObjectA<CombatBehaviorMovementIdle>(unsigned int) const;
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChildSelector<ConditionalChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorCircleDistant>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorCircleDistant>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextCloseMovement>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextCloseMovement>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFallbackToRanged>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFallbackToRanged>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorMovementIdle>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorMovementIdle>();
template CombatApproachTargetPathController * CombatPath::GetPathController<CombatApproachTargetPathController>() const;
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatTrackTargetAimController>(BGSLoadGameBuffer *, NiPointer<CombatTrackTargetAimController> &);
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> *);
template CombatBehaviorContext<CombatBehaviorContextCloseMovement>::CombatBehaviorContext();
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const> const &);
template CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>::CombatBehaviorMemberFunc(bool (CombatBehaviorContextCloseMovement::*)() const);
template CombatBehaviorStaticBlackboard<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>> const &, bool);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorMovementIdle, float>::CombatBehaviorTreeNodeObject1(float const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCircleDistant>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackToRanged>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>>::CombatPathRequest(CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>> const &);
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::CombatPathRequest(CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>> const &);
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> const &);
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(CombatPathingGoalPolicyFindTargetLocation const &, CombatPathingSearchPolicyStandard const &);
template CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> const &);
template CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(CombatPathingGoalPolicyRetreat const &, CombatPathingSearchPolicyStandard const &);
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationActor const &, CombatFlagsT<__int64>);
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationActor const &, CombatFlagsT<__int64>);
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationActor const &, CombatFlagsT<__int64>);
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationActor const &, CombatFlagsT<__int64>);
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(CombatPathingGoalPolicyRetreat const &, CombatPathingSearchPolicyStandard const &);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>>::CombatStaticBlackboard();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template CombatBehaviorContext<CombatBehaviorContextCloseMovement>::~CombatBehaviorContext();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeObject1<CombatBehaviorMovementIdle, float>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCircleDistant>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackToRanged>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT();
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel();
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::~CombatPathBuilderT();
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::~CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::~CombatPathRequestGeneric();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::~CombatPathingRequestGeneric();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template NiPointer<CombatTrackTargetAimController> & NiPointer<CombatTrackTargetAimController>::operator=(CombatTrackTargetAimController *);
template struct EmitConversion<NiPointer<CombatTrackTargetAimController>, CombatTrackTargetAimController *>;
template CombatTargetLocation * NiPointer<CombatTargetLocation>::operator->() const;
template CombatTrackTargetAimController * NiPointer<CombatTrackTargetAimController>::operator->() const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>::Abort(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::Abort(CombatBehaviorThread *) const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> * BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::Acquire(CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> *);
template CombatTrackTargetAimController * NiPointer<CombatTrackTargetAimController>::Acquire(CombatTrackTargetAimController *);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNode(BSFastNavmeshTriLocation const &, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::AddStartNode(BSFastNavmeshTriLocation const &, float);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::Build(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::CloneRequest();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> * CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CopyTo(BSPathingRequest *) const;
template CombatPathBuilder * CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CreateBuilder(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearch * CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template CombatPathingRequest * CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void CombatBehaviorChildSelector<ConditionalChildSelector>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject1<CombatBehaviorMovementIdle, float>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ConditionalChildSelector>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorCircleDistant>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObject<CombatBehaviorFallbackToRanged>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::EnterContext(CombatBehaviorThread *, CombatBehaviorStack::ObjectPtr) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>::Exit(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::Exit(CombatBehaviorThread *) const;
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template void CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();
template void CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::FinishSearch();
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::FinishedBuilding(CombatPathBuilder *);
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>::GetBuffer() const;
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetBuilderType() const;
template CombatBehaviorContextCloseMovement * CombatBehaviorContext<CombatBehaviorContextCloseMovement>::GetClass(CombatBehaviorThread *);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::GetClassType();
template unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetClassType();
template CombatBehaviorContextCloseMovement * CombatBehaviorContext<CombatBehaviorContextCloseMovement>::GetContext();
template CombatBehaviorContextCloseMovement * CombatBehaviorContextChild<CombatBehaviorContextCloseMovement, CombatBehaviorAction>::GetContext() const;
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template BSPathingRequest * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (*)(), &CombatBehaviorAccessors::GetTargetHandle>;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::GetType() const;
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>::GetValue() const;
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template void CombatBehaviorChildSelector<ConditionalChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorContext<CombatBehaviorContextCloseMovement>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer *);
template struct Emit<const NiPointer<CombatTrackTargetAimController> & (CombatBehaviorContextCloseMovement::*)() const, &CombatBehaviorContextCloseMovement::QAimController>;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::QCurrentNode() const;
template CombatPathingGoalPolicyRetreat & CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();
template CombatPathingGoalPolicyRetreat & CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatPathingGoalPolicyRetreat & CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>>::QMemberCount() const;
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> & CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::Queue(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template void BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::Release(CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> *);
template void CombatBehaviorChildSelector<ConditionalChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorContext<CombatBehaviorContextCloseMovement>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::Search();
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::SetRequest(CombatPathingRequest *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch *);
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::Start(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::StartSearch();
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template bool CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCloseMovement, bool (CombatBehaviorContextCloseMovement::*)() const>>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCloseMovement>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorCircleDistant>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackToRanged>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::Validate(CombatBehaviorTreeNode const *) const;

#ifdef BETAVERSION
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ConditionalChildSelector>>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementIdle>::DisplayDebugText(CombatBehaviorThread const *, CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template char const * CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetRequestType();
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::Search();
#endif
