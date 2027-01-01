// The inline functions and templates of headers that the original's compiler wrote out for PathFollowerStateShortcut.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingRequest;

#include <xmmintrin.h>
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
