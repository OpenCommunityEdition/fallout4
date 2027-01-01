// The inline functions and templates of headers that the original's compiler wrote out for BSLookAtModifierBoneData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/custom/modifier/bslookat/bslookatmodifierbonedata.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkEnum<BSLookAtModifierBoneData::AXIS_COLOR, signed char>::hkEnum(BSLookAtModifierBoneData::AXIS_COLOR);
template hkEnum<BSLookAtModifierBoneData::AXIS_COLOR, signed char>::hkEnum();
template struct EmitConversion<hkEnum<BSLookAtModifierBoneData::AXIS_COLOR, signed char>, BSLookAtModifierBoneData::AXIS_COLOR>;
