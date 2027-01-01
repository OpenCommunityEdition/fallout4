// The inline functions and templates of headers that the original's compiler wrote out for bhkWorldM.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkWorldM;

#include "bshavok/bhkworldm.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
