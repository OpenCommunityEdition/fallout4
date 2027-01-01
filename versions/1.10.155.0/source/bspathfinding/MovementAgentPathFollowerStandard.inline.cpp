// The inline functions and templates of headers that the original's compiler wrote out for MovementAgentPathFollowerStandard.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) MovementTweenerAgentOutputData;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) IMovementQueryPathFollowing;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/imovementformidmanager.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementquerystate.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/pathfollowerstateplayidle.h"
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
template bool BSPathingStreamWrite::Write<BSTSmartPointer<IMovementPlayIdleResult, ::BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<IMovementPlayIdleResult, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSPathingStreamWrite::Write<NiPoint3A>(NiPoint3A const &);
template BSScrapArray<ICheckEndReachedFunctor const *>::BSScrapArray(unsigned int);
template BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::~BSTArray();
template BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::operator=(PathIdleData *);
template bool BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::operator==(MovementMessage const *) const;
template bool BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::operator==(PathIdleData const *) const;
template bool BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::operator!=(MovementMessage const *) const;
template bool BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::operator!=(PathIdleData const *) const;
template ICheckEndReachedFunctor const *const & BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<ICheckEndReachedFunctor const *, ICheckEndReachedFunctor const *>::operator()(ICheckEndReachedFunctor const *const &, ICheckEndReachedFunctor const *const &) const;
template PathIdleData * BSTSmartPointerIntrusiveRefCount<PathIdleData>::Acquire(PathIdleData *);
template unsigned int BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::Add(ICheckEndReachedFunctor const *const &);
template unsigned int BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<ICheckEndReachedFunctor const *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template IMovementFormIDManager & BSTSingletonExplicit<IMovementFormIDManager>::QInstance();
template struct Emit<bool (*)(BSPathingStreamRead &, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> >::Read>;
template struct Emit<bool (*)(BSPathingStreamRead &, NiPoint3A &), &BSPathingStream::Trait<NiPoint3A>::Read>;
template void BSTSmartPointerIntrusiveRefCount<PathIdleData>::Release(PathIdleData *);
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> >::Write>;
template struct Emit<bool (*)(BSPathingStreamWrite &, const NiPoint3A &), &BSPathingStream::Trait<NiPoint3A>::Write>;
