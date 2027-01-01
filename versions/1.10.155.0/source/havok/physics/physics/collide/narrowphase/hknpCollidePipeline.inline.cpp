// The inline functions and templates of headers that the original's compiler wrote out for hknpCollidePipeline.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkBlockStreamBase { class __declspec(dllexport) RandomAccessConsumer; }
class __declspec(dllexport) hkHalf;
#ifdef BETAVERSION
namespace hkBlockStreamBase { class __declspec(dllexport) Reader; }
#endif

#include <xmmintrin.h>
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template hknpSpaceSplitter * hkPadSpu<hknpSpaceSplitter *>::operator->() const;
template hknpCollisionPair * hkBlockStream<hknpCollisionPair>::Writer::reserve(int);
