// The inline functions and templates of headers that the original's compiler wrote out for BSReverseSpineTwistModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSReverseSpineTwistModifier;

#include "havok/behavior/custom/modifier/bsreversespinetwist/bsreversespinetwistmodifier.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<float (*)(float), &hkMath::abs<float>>;

#ifdef BETAVERSION
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
#endif
