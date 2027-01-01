// The inline functions and templates of headers that the original's compiler wrote out for MovementAgentPathFollowerStandard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) ICheckEndReachedFunctorMapper;
class __declspec(dllexport) IMovementQueryPathFollowing;
class __declspec(dllexport) IMovementSetPathFollowing;
struct __declspec(dllexport) PathFollowerActionExecuteData;
struct __declspec(dllexport) PathFollowerActionPrepareData;
class __declspec(dllexport) PathIdleData;
struct __declspec(dllexport) MovementTweenerAgentOutputData;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BSPathingNode;
class __declspec(dllexport) IMovementQueryActorAvoidance;
class __declspec(dllexport) MovementAgentPathFollowerStandard;
class __declspec(dllexport) BSPathingSolution;
struct __declspec(dllexport) IMovementPlannerAgent;
class __declspec(dllexport) BSPathingGoal;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/imovementformidmanager.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/imovementsetpathfollowing.h"
#include "bspathfinding/ipathfolloweraction.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentactoravoider.h"
#include "bspathfinding/movementagentpathfollowerstandard.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/pathfollowerstateplayidle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::ConstructItems<ICheckEndReachedFunctor const *const &>(unsigned int, unsigned int, ICheckEndReachedFunctor const *const &);
template unsigned int Find<ICheckEndReachedFunctor const *, ArrayEqualFunctor<ICheckEndReachedFunctor const *, ICheckEndReachedFunctor const *>, BSScrapArrayAllocator, ICheckEndReachedFunctor const *>(BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator> const &, ICheckEndReachedFunctor const *const &, unsigned int, ArrayEqualFunctor<ICheckEndReachedFunctor const *, ICheckEndReachedFunctor const *> const &);
template unsigned int Find<ICheckEndReachedFunctor const *, BSScrapArrayAllocator, ICheckEndReachedFunctor const *>(BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator> const &, ICheckEndReachedFunctor const *const &);
template IMovementQueryState * IMovementControllerRegisterInterface::GetInterface<IMovementQueryState>();
template bool BSPathingStreamRead::Read<BSTSmartPointer<IMovementPlayIdleResult, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<IMovementPlayIdleResult, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSPathingStreamRead::Read<NiPoint3A>(NiPoint3A &);
template bool BSPathingStreamRead::ReadEnum<MovementAgentPathFollowerStandard::CANNED_TURN_STATE>(MovementAgentPathFollowerStandard::CANNED_TURN_STATE &);
template bool BSPathingStreamRead::ReadEnum<MovementAgentPathFollowerStandard::PATH_FOLLOWER_STATE>(MovementAgentPathFollowerStandard::PATH_FOLLOWER_STATE &);
template bool BSPathingStreamWrite::Write<BSTSmartPointer<IMovementPlayIdleResult, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<IMovementPlayIdleResult, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSPathingStreamWrite::Write<NiPoint3A>(NiPoint3A const &);
template bool BSPathingStreamWrite::WriteEnum<MovementAgentPathFollowerStandard::PATH_FOLLOWER_STATE>(MovementAgentPathFollowerStandard::PATH_FOLLOWER_STATE);
template AutoRegisterCreator<MovementAgentPathFollowerStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementAgentPathFollowerStandard>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSScrapArray<ICheckEndReachedFunctor const *>::BSScrapArray(unsigned int);
template BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>::BSTDerivedCreator();
template BSTSmartPointer<IMovementPlayIdleResult, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(IMovementPlayIdleResult *);
template BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template AutoRegisterCreator<MovementAgentPathFollowerStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementAgentPathFollowerStandard>::~AutoRegisterMovementAgentCreator();
template BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::~BSTArray();
template BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>::~BSTDerivedCreator();
template BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::operator=(PathIdleData *);
template bool BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::operator==(MovementMessage const *) const;
template bool BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::operator==(PathIdleData const *) const;
template bool BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::operator!=(MovementMessage const *) const;
template bool BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::operator!=(PathIdleData const *) const;
template ICheckEndReachedFunctor const *const & BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template PathIdleData * BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template IMovementParameters & BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template bool ArrayEqualFunctor<ICheckEndReachedFunctor const *, ICheckEndReachedFunctor const *>::operator()(ICheckEndReachedFunctor const *const &, ICheckEndReachedFunctor const *const &) const;
template PathIdleData * BSTSmartPointerIntrusiveRefCount<PathIdleData>::Acquire(PathIdleData *);
template unsigned int BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::Add(ICheckEndReachedFunctor const *const &);
template unsigned int BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::Clear(bool);
template MovementAgent * BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>::Destroy(MovementAgent const *) const;
template void BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template IMovementFormIDManager & BSTSingletonExplicit<IMovementFormIDManager>::QInstance();
template struct Emit<bool (*)(BSPathingStreamRead &, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> >::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, NiPoint3A &), &BSPathingStream::Trait<NiPoint3A>::Read>;
template void BSTSmartPointerIntrusiveRefCount<PathIdleData>::Release(PathIdleData *);
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> >::Write>;
template struct Emit<bool (*)(BSPathingStreamWrite &, const NiPoint3A &), &BSPathingStream::Trait<NiPoint3A>::Write>;

#ifdef BETAVERSION
template bool BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
