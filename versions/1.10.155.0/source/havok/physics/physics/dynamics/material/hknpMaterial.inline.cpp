// The inline functions and templates of headers that the original's compiler wrote out for hknpMaterial.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkReferencedObject;
class __declspec(dllexport) hkUFloat8;
class __declspec(dllexport) hknpRefMaterial;
class __declspec(dllexport) hkHalf;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hkufloat8.h"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
hkHalf (*phkMath_max2_hkHalf_hkHalf)(hkHalf, hkHalf) = &hkMath::max2<hkHalf, hkHalf>;
float (*phkMath_max2_float_hkHalf)(float, hkHalf) = &hkMath::max2<float, hkHalf>;
hkHalf (*phkMath_min2_hkHalf_hkHalf)(hkHalf, hkHalf) = &hkMath::min2<hkHalf, hkHalf>;
template hknpMaterial * hkAddByteOffset<hknpMaterial>(hknpMaterial *, __int64);
template void hkHalf::setReal<0>(float const &);
template hkEnum<hknpMaterial::CombinePolicy, unsigned char>::hkEnum();
template hkEnum<hknpMaterial::MassChangerCategory, unsigned char>::hkEnum();
template hkEnum<hknpMaterial::TriggerType, unsigned char>::hkEnum();
template hkRefPtr<hknpRefMaterial>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpRefMaterial>::~hkRefPtr();
template void hkEnum<hknpMaterial::CombinePolicy, unsigned char>::operator=(hknpMaterial::CombinePolicy);
template void hkEnum<hknpMaterial::MassChangerCategory, unsigned char>::operator=(hknpMaterial::MassChangerCategory);
template hkBool hkEnum<hknpMaterial::MassChangerCategory, unsigned char>::operator==(hknpMaterial::MassChangerCategory) const;
template struct EmitConversion<hkEnum<hknpMaterial::CombinePolicy, unsigned char>, hknpMaterial::CombinePolicy>;
template struct EmitConversion<hkEnum<hknpMaterial::MassChangerCategory, unsigned char>, hknpMaterial::MassChangerCategory>;
template struct EmitConversion<hkEnum<hknpMaterial::TriggerType, unsigned char>, hknpMaterial::TriggerType>;
template void hkFlags<void, int>::setWithMask(int, int);
