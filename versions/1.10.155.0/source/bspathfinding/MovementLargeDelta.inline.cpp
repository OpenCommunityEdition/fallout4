// The inline functions and templates of headers that the original's compiler wrote out for MovementLargeDelta.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementlargedelta.h"

template bool BSPathingStreamRead::ReadEnum<MovementLargeDelta::FROM_DIRECTION>(MovementLargeDelta::FROM_DIRECTION &);
template bool BSPathingStreamRead::ReadEnum<MovementLargeDelta::SPEED>(MovementLargeDelta::SPEED &);
template bool BSPathingStreamRead::ReadEnum<MovementLargeDelta::TO_DIRECTION>(MovementLargeDelta::TO_DIRECTION &);
template bool BSPathingStreamWrite::WriteEnum<MovementLargeDelta::FROM_DIRECTION>(MovementLargeDelta::FROM_DIRECTION);
template bool BSPathingStreamWrite::WriteEnum<MovementLargeDelta::SPEED>(MovementLargeDelta::SPEED);
template bool BSPathingStreamWrite::WriteEnum<MovementLargeDelta::TO_DIRECTION>(MovementLargeDelta::TO_DIRECTION);
