// The inline functions and templates of headers that the original's compiler wrote out for hknpMxContactSolverSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
#ifdef BETAVERSION
unsigned char (*phkMath_max2_unsigned_char_unsigned_char)(unsigned char, unsigned char) = &hkMath::max2<unsigned char, unsigned char>;
#endif
