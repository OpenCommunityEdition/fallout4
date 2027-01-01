// The inline functions and templates of headers that the original's compiler wrote out for hknpBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpBodyQualityId;
struct __declspec(dllexport) hknpMaterialId;
class __declspec(dllexport) hkQTransformf;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkTransformf;
class __declspec(dllexport) hkQuaternionf;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qtransform/hkqtransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkVector4f const & hkVector4f::getConstant<48>();
template unsigned short hkIntVector::getU16<1>() const;
template unsigned short hkIntVector::getU16<3>() const;
template unsigned short hkIntVector::getU16<5>() const;
template unsigned short hkIntVector::getU16<7>() const;
template hkFlags<hknpBody::SpuFlagsEnum, unsigned char>::hkFlags(unsigned char);
template hkFlags<hknpBody::SpuFlagsEnum, unsigned char>::hkFlags();
template hkRefPtr<hkLocalFrame>::hkRefPtr();
template void hkRefPtr<hkLocalFrame>::operator=(hkLocalFrame *);
template hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant> hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::invalid();
template unsigned char hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::valueUnchecked() const;
