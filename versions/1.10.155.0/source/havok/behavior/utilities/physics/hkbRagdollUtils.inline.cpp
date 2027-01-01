// The inline functions and templates of headers that the original's compiler wrote out for hkbRagdollUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkSimplePropertyValue;
class __declspec(dllexport) hkbPhysicsInterface;
class __declspec(dllexport) hkbRagdollUtils;

#include <xmmintrin.h>
#include "havok/behavior/utilities/physics/hkbragdollutils.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/properties/hksimpleproperty.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkFixedArray<hkBool>::hkFixedArray();
template hkLocalBuffer<hkBool>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkBool *>::hkPadSpu();
template hkLocalBuffer<hkBool>::~hkLocalBuffer();
template void hkPadSpu<hkBool *>::operator=(hkBool *);
template hkBool & hkFixedArray<hkBool>::operator[](int);
template struct EmitConversion<hkPadSpu<hkBool *>, hkBool *>;
template hkBool * hkPadSpu<hkBool *>::val() const;
