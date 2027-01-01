// The inline functions and templates of headers that the original's compiler wrote out for hknpCharacterMovementUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/utils/hknpcharactermovementutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkBool hkEnum<hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace, unsigned char>::operator==(hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace) const;
