// The inline functions and templates of headers that the original's compiler wrote out for MovementCorrection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementcorrection.h"
#include "bspathfinding/movementdefines.h"

template bool BSPathingStreamRead::ReadEnum<MovementCorrection::CORRECTION_TYPE>(MovementCorrection::CORRECTION_TYPE &);
template bool BSPathingStreamWrite::WriteEnum<MovementCorrection::CORRECTION_TYPE>(MovementCorrection::CORRECTION_TYPE);
