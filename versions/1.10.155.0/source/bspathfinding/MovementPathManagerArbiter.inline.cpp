// The inline functions and templates of headers that the original's compiler wrote out for MovementPathManagerArbiter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementPathManagerDataTracker;
class __declspec(dllexport) IMovementQueryPathingState;
class __declspec(dllexport) IMovementSetGoal;
class __declspec(dllexport) MovementPathManagerNullTracker;
class __declspec(dllexport) MovementMessageNewPath;
class __declspec(dllexport) MovementMessageUpdateRequestImmediate;
class __declspec(dllexport) IMovementPlannerSetArbitration;
class __declspec(dllexport) IMovementSetPathFollowing;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BSPathingRequest;
struct __declspec(dllexport) MovementUpdateDataLargeDelta;
struct __declspec(dllexport) MovementUpdateDataSmallDelta;
struct __declspec(dllexport) IMovementPathManagerAgent;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementplannersetarbitration.h"
#include "bspathfinding/imovementquerypathingstate.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementsetgoal.h"
#include "bspathfinding/imovementsetpathfollowing.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bspathfinding/movementmessagesetstaticpath.h"
#include "bspathfinding/movementpathmanagerarbiter.h"
#include "bspathfinding/movementupdatedata.h"
#include "bspathfinding/velocityobstacle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessageNewPath, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessagePathCleared, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessagePathComplete, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessagePathFailed, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessageSetStaticPath, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::ConstructItems<IMovementPathManagerAgent *const &>(unsigned int, unsigned int, IMovementPathManagerAgent *const &);
template unsigned int Find<IMovementPathManagerAgent *, ArrayEqualFunctor<IMovementPathManagerAgent *, IMovementPathManagerAgent *>, BSTArrayHeapAllocator, IMovementPathManagerAgent *>(BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator> const &, IMovementPathManagerAgent *const &, unsigned int, ArrayEqualFunctor<IMovementPathManagerAgent *, IMovementPathManagerAgent *> const &);
template unsigned int Find<IMovementPathManagerAgent *, BSTArrayHeapAllocator, IMovementPathManagerAgent *>(BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator> const &, IMovementPathManagerAgent *const &);
template IMovementPlannerSetArbitration * IMovementControllerRegisterInterface::GetInterface<IMovementPlannerSetArbitration>();
template IMovementSetPathFollowing * IMovementControllerRegisterInterface::GetInterface<IMovementSetPathFollowing>();
template bool BSPathingStreamRead::ReadEnum<MovementPathManagerArbiter::PATH_MANAGER_STATE>(MovementPathManagerArbiter::PATH_MANAGER_STATE &);
template bool BSPathingStreamWrite::WriteEnum<MovementPathManagerArbiter::PATH_MANAGER_STATE>(MovementPathManagerArbiter::PATH_MANAGER_STATE);
template AutoRegisterCreator<MovementPathManagerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::AutoRegisterFactory(BSFixedString const &);
template BSScrapArray<MovementPathManagerAgentReturnData>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<MovementPathManagerAgentReturnData, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>::BSTDerivedCreator();
template BSTSingletonImplicit<MovementPathManagerNullTracker>::BSTSingletonImplicit();
template BSTSmartPointer<MovementMessageNewPath, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageNewPath *);
template BSTSmartPointer<MovementMessagePathCleared, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessagePathCleared *);
template BSTSmartPointer<MovementMessagePathComplete, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessagePathComplete *);
template BSTSmartPointer<MovementMessagePathFailed, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessagePathFailed *);
template BSTSmartPointer<MovementMessageSetStaticPath, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageSetStaticPath *);
template IMovementAgentDataTracker<IMovementPathManagerAgent, MovementPathManagerAgentReturnData::AGENT_RESULT>::IMovementAgentDataTracker();
template AutoRegisterCreator<MovementPathManagerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32>>::~AutoRegisterFactory();
template BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<MovementPathManagerAgentReturnData, BSScrapArrayAllocator>::~BSTArray();
template BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>::~BSTDerivedCreator();
template BSTSingletonImplicit<MovementPathManagerNullTracker>::~BSTSingletonImplicit();
template BSTSmartPointer<MovementMessageNewPath, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementMessagePathCleared, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementMessagePathComplete, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementMessagePathFailed, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<MovementMessageSetStaticPath, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template IMovementAgentDataTracker<IMovementPathManagerAgent, MovementPathManagerAgentReturnData::AGENT_RESULT>::~IMovementAgentDataTracker();
template IMovementPathManagerAgent *& BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int);
template IMovementPathManagerAgent *const & BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template MovementPathManagerAgentReturnData & BSTArray<MovementPathManagerAgentReturnData, BSScrapArrayAllocator>::operator[](unsigned int);
template bool ArrayEqualFunctor<IMovementPathManagerAgent *, IMovementPathManagerAgent *>::operator()(IMovementPathManagerAgent *const &, IMovementPathManagerAgent *const &) const;
template MovementMessageNewPath * BSTSmartPointerIntrusiveRefCount<MovementMessageNewPath>::Acquire(MovementMessageNewPath *);
template MovementMessagePathCleared * BSTSmartPointerIntrusiveRefCount<MovementMessagePathCleared>::Acquire(MovementMessagePathCleared *);
template MovementMessagePathComplete * BSTSmartPointerIntrusiveRefCount<MovementMessagePathComplete>::Acquire(MovementMessagePathComplete *);
template MovementMessagePathFailed * BSTSmartPointerIntrusiveRefCount<MovementMessagePathFailed>::Acquire(MovementMessagePathFailed *);
template MovementMessageSetStaticPath * BSTSmartPointerIntrusiveRefCount<MovementMessageSetStaticPath>::Acquire(MovementMessageSetStaticPath *);
template unsigned int BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::Add(IMovementPathManagerAgent *const &);
template unsigned int BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<MovementPathManagerAgentReturnData, BSScrapArrayAllocator>::Clear(bool);
template MovementArbiter * BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>::Create() const;
template void BSTDerivedCreator<MovementPathManagerArbiter, MovementArbiter>::Destroy(MovementArbiter const *) const;
template void BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<MovementPathManagerAgentReturnData, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<MovementPathManagerAgentReturnData, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template MovementPathManagerNullTracker & BSTSingletonImplicit<MovementPathManagerNullTracker>::QInstance();
template void BSTSmartPointerIntrusiveRefCount<MovementMessageNewPath>::Release(MovementMessageNewPath *);
template void BSTSmartPointerIntrusiveRefCount<MovementMessagePathCleared>::Release(MovementMessagePathCleared *);
template void BSTSmartPointerIntrusiveRefCount<MovementMessagePathComplete>::Release(MovementMessagePathComplete *);
template void BSTSmartPointerIntrusiveRefCount<MovementMessagePathFailed>::Release(MovementMessagePathFailed *);
template void BSTSmartPointerIntrusiveRefCount<MovementMessageSetStaticPath>::Release(MovementMessageSetStaticPath *);
template void BSTArray<IMovementPathManagerAgent *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

#ifdef BETAVERSION
template bool BSTArray<MovementPathManagerAgentReturnData, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
#endif
