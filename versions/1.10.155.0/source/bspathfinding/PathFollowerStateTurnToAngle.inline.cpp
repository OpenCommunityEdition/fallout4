// The inline functions and templates of headers that the original's compiler wrote out for PathFollowerStateTurnToAngle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoremath.h"
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/movementdefines.h"

template bool BSPathingStreamRead::Read<BSPathingFaceTarget>(BSPathingFaceTarget &);
template bool BSPathingStreamWrite::Write<BSPathingFaceTarget>(BSPathingFaceTarget const &);
template bool BSPathingStream::Trait<BSPathingFaceTarget>::Read(BSPathingStreamRead &, BSPathingFaceTarget &);
template bool BSPathingStream::Trait<BSPathingFaceTarget>::Write(BSPathingStreamWrite &, BSPathingFaceTarget const &);
