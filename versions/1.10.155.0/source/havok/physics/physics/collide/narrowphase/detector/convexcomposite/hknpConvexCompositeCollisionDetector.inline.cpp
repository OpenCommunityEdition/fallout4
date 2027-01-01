// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexCompositeCollisionDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkBlockStreamBase { class __declspec(dllexport) Writer; }
struct __declspec(dllexport) hknpAngularTimType;

#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/hknptypes.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template unsigned int const * hkAddByteOffsetConst<unsigned int>(unsigned int const *, __int64);
template hknpCollisionCache const * hkAddByteOffsetConst<hknpCollisionCache>(hknpCollisionCache const *, __int64);
template hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::hkFlags(unsigned int);
template hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::hkFlags();
template hkIntSpaceUtil * hkPadSpu<hkIntSpaceUtil *>::operator->() const;
template hknpCollisionCache * hkBlockStream<hknpCollisionCache>::Writer::advanceAndReserveNext(int, int);
template hknpShapeTagPathEntry const * hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::begin() const;
template unsigned int hkFlags<hknpBodyQuality::FlagsEnum, unsigned int>::get() const;
template void hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::setAll(unsigned short);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
unsigned short (*phkMath_min2_unsigned_short_unsigned_short)(unsigned short, unsigned short) = &hkMath::min2<unsigned short, unsigned short>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
int (*phkMath_min2_int_unsigned_char)(int, unsigned char) = &hkMath::min2<int, unsigned char>;
#endif
