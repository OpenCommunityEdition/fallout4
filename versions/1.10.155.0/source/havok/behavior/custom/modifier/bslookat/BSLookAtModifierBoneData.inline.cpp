// The inline functions and templates of headers that the original's compiler wrote out for BSLookAtModifierBoneData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hkEnum<BSLookAtModifierBoneData::AXIS_COLOR, signed char>::hkEnum(BSLookAtModifierBoneData::AXIS_COLOR);
template hkEnum<BSLookAtModifierBoneData::AXIS_COLOR, signed char>::hkEnum();

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
