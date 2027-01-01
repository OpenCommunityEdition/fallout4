// The inline functions and templates of headers that the original's compiler wrote out for BSPassByTargetTriggerModifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPassByTargetTriggerModifier;
class __declspec(dllexport) BSIPassByTargetTriggerModifierSingleton;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/behavior/custom/modifier/bspassbytargettrigger/bsipassbytargettriggermodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bspassbytargettrigger/bspassbytargettriggermodifier.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
