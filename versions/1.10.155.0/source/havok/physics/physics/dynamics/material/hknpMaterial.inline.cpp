// The inline functions and templates of headers that the original's compiler wrote out for hknpMaterial.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkReferencedObject;
class __declspec(dllexport) hknpRefMaterial;
class __declspec(dllexport) hkHalf;

#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"

template hknpMaterial * hkAddByteOffset<hknpMaterial>(hknpMaterial *, __int64);
template void hkHalf::setReal<0>(float const &);
template hkEnum<hknpMaterial::CombinePolicy, unsigned char>::hkEnum<hknpMaterial::CombinePolicy, unsigned char>();
template hkEnum<hknpMaterial::MassChangerCategory, unsigned char>::hkEnum<hknpMaterial::MassChangerCategory, unsigned char>();
template hkEnum<hknpMaterial::TriggerType, unsigned char>::hkEnum<hknpMaterial::TriggerType, unsigned char>();
template hkRefPtr<hknpRefMaterial>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hknpRefMaterial>::~hkRefPtr<hknpRefMaterial>();
template void hkEnum<hknpMaterial::CombinePolicy, unsigned char>::operator=(hknpMaterial::CombinePolicy);
template void hkEnum<hknpMaterial::MassChangerCategory, unsigned char>::operator=(hknpMaterial::MassChangerCategory);
template hkBool hkEnum<hknpMaterial::MassChangerCategory, unsigned char>::operator==(hknpMaterial::MassChangerCategory) const;
template void hkFlags<void, int>::setWithMask(int, int);
