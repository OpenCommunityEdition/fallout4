// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexCompositeCollisionDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkBlockStreamBase { class __declspec(dllexport) Writer; }
class __declspec(dllexport) hknpQueryAabbNmpUtil;
struct __declspec(dllexport) hknpCompositeCollisionCache;
struct __declspec(dllexport) hknpAngularTimType;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/physics/physics/collide/query/hknpqueryaabbnmputil.h"
#include "havok/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/physics/physics/collide/shape/composite/hknpsparsecompactmap.h"
#include "havok/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/physics/physics/hknptypes.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/query/hknpqueryaabbnmputil.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionproperties.h"
#include "havok/source/physics/physics/hknptypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
unsigned short (*phkMath_min2_unsigned_short_unsigned_short)(unsigned short, unsigned short) = &hkMath::min2<unsigned short, unsigned short>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
int (*phkMath_min2_int_unsigned_char)(int, unsigned char) = &hkMath::min2<int, unsigned char>;
template unsigned int const * hkAddByteOffsetConst<unsigned int>(unsigned int const *, __int64);
template hknpCollisionCache const * hkAddByteOffsetConst<hknpCollisionCache>(hknpCollisionCache const *, __int64);
template hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::hkFlags(unsigned int);
template hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::hkFlags();
template struct EmitConversion<hkPadSpu<hknpMotionProperties const *>, hknpMotionProperties const *>;
template hkIntSpaceUtil * hkPadSpu<hkIntSpaceUtil *>::operator->() const;
template hknpCollisionCache * hkBlockStream<hknpCollisionCache>::Writer::advanceAndReserveNext(int, int);
template hknpShapeTagPathEntry const * hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::begin() const;
template unsigned int hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::get() const;
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::setAll(unsigned short);
