// The inline functions and templates of headers that the original's compiler wrote out for hknpCollidePipeline.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkBlockStreamBase { class __declspec(dllexport) RandomAccessConsumer; }
struct __declspec(dllexport) hknpJacobianConsumer;
struct __declspec(dllexport) hknpCollisionCache;
class __declspec(dllexport) hkHalf;
namespace hkBlockStreamBase { class __declspec(dllexport) Reader; }

#include <xmmintrin.h>
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template struct EmitConversion<hkPadSpu<hkBlockStream<char> *>, hkBlockStream<char> *>;
template struct EmitConversion<hkPadSpu<hknpBody *>, hknpBody *>;
template struct EmitConversion<hkPadSpu<hknpMotion *>, hknpMotion *>;
template struct EmitConversion<hkPadSpu<hknpBodyQuality const *>, hknpBodyQuality const *>;
template hknpSpaceSplitter * hkPadSpu<hknpSpaceSplitter *>::operator->() const;
template hknpCollisionPair * hkBlockStream<hknpCollisionPair>::Writer::reserve(int);
