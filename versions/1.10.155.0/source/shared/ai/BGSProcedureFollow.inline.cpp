// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFollow.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorState;
#ifdef BETAVERSION
class __declspec(dllexport) BSPathingGoal;
#endif

#include "bscore/bstarray.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementparameters.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actorstate.h"
#include "game/ai/combat/combatgroup.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#ifdef BETAVERSION
#include "bspathfinding/bspathinggoal.h"
#endif

template bool BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>::operator==<BSPathingCell, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingCell, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator!=<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSPathingStreamRead::Read<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
template bool BSPathingStreamWrite::Write<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>>(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> && std::move<BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &>(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &&);
template bool BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingRequest const *) const;
template bool BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingSolution const *) const;
template bool BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator==(IMovementParameters const *) const;
template bool BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>::operator!=(BSPathingRequest const *) const;
template bool BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>::operator!=(BSPathingSolution const *) const;
template bool BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator!=(IMovementParameters const *) const;
template IMovementParameters * BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template CombatMember const & BSTArray<CombatMember, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template CombatGroup *const & NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::GetAt(unsigned int) const;
template unsigned int NiTArray<CombatGroup *, NiTMallocInterface<CombatGroup *>>::GetSize() const;
