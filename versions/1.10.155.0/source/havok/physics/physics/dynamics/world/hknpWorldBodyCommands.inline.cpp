// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldBodyCommands.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
float (*phkMath_asin)(const float) = &hkMath::asin;
unsigned short (*phkMath_min2_unsigned_short_int)(unsigned short, int) = &hkMath::min2<unsigned short, int>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template unsigned int hkVector4f::allExactlyEqualZero<3>() const;
