// The inline functions and templates of headers that the original's compiler wrote out for hknpShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpShapeMassProperties;
class __declspec(dllexport) hkRefCountedProperties;

#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/properties/hkrefcountedproperties.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template hknpShape::SdfContactPoint * hkAllocateStack<hknpShape::SdfContactPoint>(int, char const *);
template void hkDeallocateStack<hknpShape::SdfContactPoint>(hknpShape::SdfContactPoint *, int);
template void hkSimdFloat32::store<1>(float *) const;
template hkBool hkEnum<hknpCollisionDispatchType::Enum, unsigned char>::operator==(hknpCollisionDispatchType::Enum) const;
template hknpShape::SdfContactPoint * hkBlockStream<hknpShape::SdfContactPoint>::Writer::reserve(int);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
#endif
