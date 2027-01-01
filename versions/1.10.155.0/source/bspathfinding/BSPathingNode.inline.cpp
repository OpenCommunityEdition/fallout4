// The inline functions and templates of headers that the original's compiler wrote out for BSPathingNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageactivatedoor.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<MovementMessage, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageActivateDoor *);
template MovementMessageActivateDoor * BSTSmartPointerIntrusiveRefCount<MovementMessageActivateDoor>::Acquire(MovementMessageActivateDoor *);
