// The inline functions and templates of headers that the original's compiler wrote out for MovementArbitrationVectorAdd.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/movementarbitrationmaxweight.h"
#include "bspathfinding/movementarbitrationscheme.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementtypes.h"

template MovementArbitrationScheme<MovementVector>::MovementArbitrationScheme();
template MovementArbitrationScheme<MovementVector>::~MovementArbitrationScheme();
template bool MovementArbitrationMaxWeight<MovementVector>::DoArbitrate(WeightedModifierVisitor<MovementVector> &, MovementVector &);
