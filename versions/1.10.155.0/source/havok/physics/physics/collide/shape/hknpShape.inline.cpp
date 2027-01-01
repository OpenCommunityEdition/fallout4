// The inline functions and templates of headers that the original's compiler wrote out for hknpShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRefCountedProperties;

#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/properties/hkrefcountedproperties.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

template void hkSimdFloat32::store<1>(float *) const;
template hkBool hkEnum<hknpCollisionDispatchType::Enum, unsigned char>::operator==(hknpCollisionDispatchType::Enum) const;
