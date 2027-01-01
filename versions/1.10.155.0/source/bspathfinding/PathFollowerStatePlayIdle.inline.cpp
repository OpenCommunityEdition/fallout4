// The inline functions and templates of headers that the original's compiler wrote out for PathFollowerStatePlayIdle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/pathfollowerstateplayidle.h"
#include "bssystem/bstsmartpointer.h"

template bool BSPathingStreamRead::ReadEnum<PathFollowerStatePlayIdle::STATE>(PathFollowerStatePlayIdle::STATE &);
template bool BSPathingStreamWrite::WriteEnum<PathFollowerStatePlayIdle::STATE>(PathFollowerStatePlayIdle::STATE);
template BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathIdleData, ::BSTSmartPointerIntrusiveRefCount> const &);
