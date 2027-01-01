// The inline functions and templates of headers that the original's compiler wrote out for MovementSelectIdleUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IMovementQueryPathFollowing;
struct __declspec(dllexport) ISelectIdleFilter;

#include "bscore/bscoremath.h"
#include "bscore/bstobjectarena.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/idleselectionmovementdata.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bsfixedstring.h"

template bool BSPathingStreamRead::Read<BSFixedString>(BSFixedString &);
template bool BSPathingStreamWrite::Write<BSFixedString>(BSFixedString const &);
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::Iterator(IdleResultMovementData *, BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page *);
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::Iterator(BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &);
template bool BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator==(BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &) const;
template bool BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator!=(BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator const &) const;
template IdleResultMovementData & BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator*();
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator & BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator::operator++();
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Begin() const;
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::End() const;
template IdleResultMovementData const * BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::PageEndT(BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Page const *);
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::begin() const;
template BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Iterator BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::end() const;
