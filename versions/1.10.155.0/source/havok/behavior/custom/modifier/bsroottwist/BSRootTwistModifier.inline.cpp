// The inline functions and templates of headers that the original's compiler wrote out for BSRootTwistModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSRootTwistModifier;

#include "havok/behavior/custom/modifier/bsroottwist/bsroottwistmodifier.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkEnum<BSRootTwistModifier::SetTwistMethod, signed char>::hkEnum(BSRootTwistModifier::SetTwistMethod);
template hkEnum<BSRootTwistModifier::SetTwistMethod, signed char>::hkEnum();
template hkBool hkEnum<BSRootTwistModifier::SetTwistMethod, signed char>::operator==(BSRootTwistModifier::SetTwistMethod) const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
#endif
