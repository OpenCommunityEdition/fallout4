// The inline functions and templates of headers that the original's compiler wrote out for BSLookAtModifierUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/behavior/custom/modifier/bslookat/bslookatmodifierutils.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifier.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkBool hkEnum<BSLookAtModifier::CHARACTER_TYPE, signed char>::operator==(BSLookAtModifier::CHARACTER_TYPE) const;
template hkBool hkEnum<BSLookAtModifier::TARGET, signed char>::operator!=(BSLookAtModifier::TARGET) const;
template struct Emit<void (BSLookAtModifierUtils::LimitAngles::*)(), &BSLookAtModifierUtils::LimitAngles::Reset>;
template struct Emit<void (BSLookAtModifierUtils::TargetAngles::*)(), &BSLookAtModifierUtils::TargetAngles::Reset>;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
#endif
