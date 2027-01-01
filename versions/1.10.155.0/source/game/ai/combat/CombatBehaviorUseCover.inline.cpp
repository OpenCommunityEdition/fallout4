// The inline functions and templates of headers that the original's compiler wrote out for CombatBehaviorUseCover.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) ActorStance;
class __declspec(dllexport) CombatBehaviorFindCover;
class __declspec(dllexport) CombatBehaviorWaitBehindCover;
class __declspec(dllexport) CombatMovementEvent;
class __declspec(dllexport) AITimer;
class __declspec(dllexport) CombatBehaviorIgnoreFailure;
class __declspec(dllexport) CombatCoverLocation;
class __declspec(dllexport) CombatBehaviorAccessors;
class __declspec(dllexport) CombatBehaviorContextCover;
class __declspec(dllexport) CombatRange;
class __declspec(dllexport) CombatInventory;
class __declspec(dllexport) CombatConnectedCoverLocation;
class __declspec(dllexport) CombatPath;
class __declspec(dllexport) CombatBehaviorThread;
class __declspec(dllexport) CombatSuppressiveFireRequest;
#endif

#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/setting.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatbehaviorusecover.h"
#include "game/ai/combat/combatbehaviorusecover.local.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatevent.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "game/ai/combat/combattunnelpath.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actordefshared.h"
#include "shared/misc/xgamesetting.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>::operator unsigned int() const;
template CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>::operator unsigned int() const;
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>::operator float() const;
template CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>::operator float() const;
template CombatPtr::operator CombatBehaviorAttackFromCover *() const;
template CombatPtr::operator CombatBehaviorWaitBehindCover *() const;
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>::operator bool() const;
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>::operator bool() const;
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>::operator bool() const;
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>::operator bool() const;
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>::operator bool() const;
template CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>::operator bool() const;
template CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>::operator bool() const;
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>::operator bool() const;
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSelectorNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>(char const *, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>(char const *, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeF<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>(char const *, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChildSelector<RandomChoiceChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorAttackFromCover>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorBlindFireFromCover>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChangeCoverDirection>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChangeCoverPosition>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChangeCoverStance>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCoverAdvance>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCoverFlank>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCoverPairedRush>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCoverRush>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFindCover>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorIgnoreFailure>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorLoop>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorWaitBehindCover>();
template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template bool OpLessThan::Apply<bool, CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float>(CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const> const &, float const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPath * CombatPathUtilities::CreateCombatPath<CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>> const &, bool);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateContext<CombatBehaviorContextCover>();
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>(bool (CombatBehaviorContextCover::*)());
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>(float (CombatBehaviorContextCover::*)() const);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>> CombatBehaviorTree::CreateExpression<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>(bool (CombatBehaviorContextCover::*)() const);
template CombatPath * CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>(Actor *, CombatPathingGoalPolicyFindFlankCover const &, CombatPathingSearchPolicyStandard const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorAttackFromCover>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorBlindFireFromCover>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChangeCoverDirection>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChangeCoverPosition>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorChangeCoverStance>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorCoverAdvance>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorCoverFlank>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorCoverPairedRush>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorCoverRush>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFindCover>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorIgnoreFailure>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorLoop>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorWaitBehindCover>();
template CombatBehaviorTreeNode * CombatBehaviorTree::CreateObject<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorTreeNode * CombatBehaviorTree::EvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>> const &);
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> const>(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> const *);
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyFindFlankCover>();
template CombatPathingGoalPolicyFindFlankCover * CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyFindFlankCover>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChildSelector<RandomChoiceChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChildSelector<RandomChoiceChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorAttackFromCover>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorAttackFromCover>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorBlindFireFromCover>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorBlindFireFromCover>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChangeCoverDirection>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChangeCoverDirection>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChangeCoverPosition>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChangeCoverPosition>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorChangeCoverStance>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorChangeCoverStance>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorContextCover>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorContextCover>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorCoverAdvance>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorCoverAdvance>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorCoverFlank>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorCoverFlank>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorCoverPairedRush>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorCoverPairedRush>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorCoverRush>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorCoverRush>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorFindCover>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorFindCover>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorIgnoreFailure>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorIgnoreFailure>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorLoop>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorLoop>();
template unsigned int CombatBehaviorStack::GetObjectSize<CombatBehaviorWaitBehindCover>();
template unsigned int CombatBehaviorStackUtilities::GetObjectSize<CombatBehaviorWaitBehindCover>();
template bool CombatEventSource::IsEventRegistered<CombatMovementEvent const>() const;
template bool CombatEventSource::IsRegistered<CombatMovementEvent const>(CombatDelegateBase const &) const;
template bool CombatEventSource::Notify<CombatMovementEvent>(CombatMovementEvent const &);
template bool CombatEventSource::NotifyInternal<CombatMovementEvent const>(CombatMovementEvent const &);
template void Shuffle<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>>(BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>> &);
template AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::AutoRegisterCombatPathingRequestGenericPath();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatFindCoverPathSpeedController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
template BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>>::BSTArray();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::BSTDerivedCreator();
template BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>::BSTDerivedCreator();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>>::BSTSingletonImplicit();
template BSTSmallArray<CombatConnectedCoverLocation, 16>::BSTSmallArray();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> *);
template CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>::CombatBehaviorBinaryExpression(CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const> const &, float const &);
template CombatBehaviorContext<CombatBehaviorContextCover>::CombatBehaviorContext();
template CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatActorHitEvent const>::CombatBehaviorEventSink();
template CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>::CombatBehaviorEventSink();
template CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest>::CombatBehaviorEventSink();
template CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>::CombatBehaviorExpression(CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>::CombatBehaviorExpression(CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> const &);
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>::CombatBehaviorExpression(CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot> const &);
template CombatBehaviorFallbackSelector<RandomChanceChildSelector>::CombatBehaviorFallbackSelector();
template CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>::CombatBehaviorMemberFunc(bool (CombatBehaviorContextCover::*)());
template CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>::CombatBehaviorMemberFunc(float (CombatBehaviorContextCover::*)() const);
template CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>::CombatBehaviorMemberFunc(bool (CombatBehaviorContextCover::*)() const);
template CombatBehaviorStaticBlackboard<CombatBehaviorContextCover, CombatBehaviorContextBase>::CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>> const &, bool);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>> const &, bool);
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>::CombatBehaviorTreeConditionalNode(CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>> const &, bool);
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>::CombatBehaviorTreeNodeEvaluateFunction(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>> const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>::CombatBehaviorTreeNodeObject1(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>::CombatBehaviorTreeNodeObject1(CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>> const &);
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorAttackFromCover>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorBlindFireFromCover>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverDirection>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverPosition>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCoverPairedRush>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCoverRush>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorWaitBehindCover>::CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>::CombatBehaviorTreeValueNodeT(CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>> const &, CombatBehaviorTreeNode *);
template CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>::CombatBehaviorUnaryExpression(CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::CombatPathRequest(CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>> const &);
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> const &);
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(CombatPathingGoalPolicyFindFlankCover const &, CombatPathingSearchPolicyStandard const &);
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(CombatPathingGoalPolicyFindFlankCover const &, CombatPathingSearchPolicyStandard const &);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>::CombatStaticBlackboardMemberArray();
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatFindCoverPathSpeedController>::~AutoRegisterCombatObject();
template AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::~AutoRegisterCombatPathingRequestGeneric();
template AutoRegisterCombatPathingRequestGenericPath<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard, CombatPathDestinationNone>::~AutoRegisterCombatPathingRequestGenericPath();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatFindCoverPathSpeedController, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>>::~BSTArray();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>::~BSTDerivedCreator();
template BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>>::~BSTSingletonImplicit();
template BSTSmartPointer<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template CombatBehaviorContext<CombatBehaviorContextCover>::~CombatBehaviorContext();
template CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatActorHitEvent const>::~CombatBehaviorEventSink();
template CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>::~CombatBehaviorEventSink();
template CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest>::~CombatBehaviorEventSink();
template CombatBehaviorStaticBlackboard<CombatBehaviorContextCover, CombatBehaviorContextBase>::~CombatBehaviorStaticBlackboard();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>::~CombatBehaviorTreeConditionalNode();
template CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::~CombatBehaviorTreeCreateContextNode();
template CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>::~CombatBehaviorTreeNodeEvaluateFunction();
template CombatBehaviorTreeNodeObject1<CombatBehaviorFindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection> *), SettingT<GameSettingCollection> *>>>::~CombatBehaviorTreeNodeObject1();
template CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorAttackFromCover>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorBlindFireFromCover>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverDirection>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverPosition>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCoverPairedRush>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorCoverRush>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorLoop>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObject<CombatBehaviorWaitBehindCover>::~CombatBehaviorTreeNodeObject();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::~CombatBehaviorTreeNodeObjectBase();
template CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>::~CombatBehaviorTreeValueNodeT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT();
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel();
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::~CombatPathBuilderT();
template CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::~CombatPathRequest();
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::~CombatPathRequestGeneric();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::~CombatPathingRequestGeneric();
template CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>::~CombatStaticBlackboard();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>::~CombatStaticBlackboardMemberArray();
template CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>> CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>::operator!();
template CombatPath & NiPointer<CombatPath>::operator*() const;
template void CombatDelegate<void (CombatMovementEvent const &)>::operator()(CombatMovementEvent const &) const;
template void CombatBehaviorContext<CombatBehaviorContextCover>::Abort();
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> * BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::Acquire(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> *);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNode(BSFastNavmeshTriLocation const &, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::AddStartNode(BSFastNavmeshTriLocation const &, float);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>::AllocateBuffer(unsigned int);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();
template void BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>>::Clear(bool);
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> * CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Create() const;
template BSPathingRequest * BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>::Create() const;
template CombatPathBuilder * CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CreateBuilder(BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathingRequest * CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();
template void CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>::DeallocateBuffer(unsigned int);
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTDerivedCreator<CombatFindCoverPathSpeedController, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>>::DestructItems(unsigned int, unsigned int);
template void CombatBehaviorChildSelector<RandomChoiceChildSelector>::Enter();
template void CombatBehaviorFallbackSelector<RandomChanceChildSelector>::Enter();
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>::Enter(CombatBehaviorThread *) const;
template void CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatActorHitEvent const>::EvalBehaviorFunction(CombatPtr const &, CombatActorHitEvent const &);
template void CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>::EvalBehaviorFunction(CombatPtr const &, CombatSuppressiveFireRequest &);
template void CombatBehaviorEventSink<CombatBehaviorWaitBehindCover, CombatSuppressiveFireRequest>::EvalBehaviorFunction(CombatPtr const &, CombatSuppressiveFireRequest &);
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>::FindMember(BSFixedString const &) const;
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::FinishedBuilding(CombatPathBuilder *);
template CombatConnectedCoverLocation const & BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>>::GetAt(unsigned int) const;
template char * CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>::GetBuffer() const;
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::GetBuilderType() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::GetClassType();
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::GetClassType();
template unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::GetClassType();
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
template unsigned int CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>::GetMemberSize();
template unsigned int CombatBehaviorContext<CombatBehaviorContextCover>::GetObjectExtraSize();
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;
template BSPathingRequest * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> * CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>, float, OpLessThan>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>, OpNot>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::GetType() const;
template BSFixedString const & CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::GetType() const;
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::GetType() const;
template unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const>>>::GetValue() const;
template float CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const>>>::GetValue() const;
template void CombatBehaviorChildSelector<RandomChoiceChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorContext<CombatBehaviorContextCover>::LoadGame(BGSLoadFormBuffer *);
template void CombatBehaviorFallbackSelector<RandomChanceChildSelector>::LoadGame(BGSLoadFormBuffer *);
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::LoadGame(BGSLoadGameBuffer *);
template struct Emit<const NiPointer<CombatCoverLocation> & (CombatBehaviorContextCover::*)() const, &CombatBehaviorContextCover::QCoverLocation>;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::QCurrentNode() const;
template CombatPathingGoalPolicyFindFlankCover & CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();
template CombatPathingGoalPolicyFindFlankCover & CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatPathingGoalPolicyFindFlankCover & CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>> & BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>>::QInstance();
template CombatStaticBlackboardMemberBase const * CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>::QMember(unsigned int) const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>::QMemberCount() const;
template unsigned int CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>::QMemberSize() const;
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> & CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::Queue(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();
template void BSTSmartPointerIntrusiveRefCount<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::Release(CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> *);
template void CombatBehaviorChildSelector<RandomChoiceChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorContext<CombatBehaviorContextCover>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatBehaviorFallbackSelector<RandomChanceChildSelector>::SaveGame(BGSSaveFormBuffer *) const;
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCover, CombatBehaviorContextBase>>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::SetRequest(CombatPathingRequest *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();
template bool CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::SetupSearch(CombatNavmeshSearch *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::StartSearch();
template void BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256>>::Swap(unsigned int, unsigned int);
template void CombatBehaviorFallbackSelector<RandomChanceChildSelector>::Update();
template void CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)()>>>::Update(CombatBehaviorThread *) const;
template void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
template bool CombatBehaviorChildSelector<RandomChoiceChildSelector>::Validate(CombatBehaviorTreeNode const *);
template bool CombatBehaviorFallbackSelector<RandomChanceChildSelector>::Validate(CombatBehaviorTreeNode const *);
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>::Validate(CombatBehaviorTreeNode const *) const;
template bool CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>::Validate(CombatBehaviorTreeNode const *) const;
#endif
