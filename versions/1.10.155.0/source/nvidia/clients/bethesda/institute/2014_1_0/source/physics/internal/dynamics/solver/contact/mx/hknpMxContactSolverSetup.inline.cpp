// The inline functions and templates of headers that the original's compiler wrote out for hknpMxContactSolverSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
unsigned char (*phkMath_max2_unsigned_char_unsigned_char)(unsigned char, unsigned char) = &hkMath::max2<unsigned char, unsigned char>;
#endif
