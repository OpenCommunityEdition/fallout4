// The inline functions and templates of headers that the original's compiler wrote out for hknpCompositeCompositeCollisionDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpAabbQuery;
struct __declspec(dllexport) hknpGskCollisionCache;
namespace hkBlockStreamBase { class __declspec(dllexport) RandomAccessConsumer; }
struct __declspec(dllexport) hknpCollisionCache;
struct __declspec(dllexport) hknpSetShapeKeyACollisionCache;
class __declspec(dllexport) hknpMotion;
struct __declspec(dllexport) hknpShapeKeyPath;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkfixedinplacearray.h"
#include "havok/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/monitor/hkmonitorstream.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/physics/physics/hknptypes.h"
#include "havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyquality.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/source/physics/physics/hknptypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hknpManifold * hkAllocateStack<hknpManifold>(int, char const *);
template void hkDeallocateStack<hknpManifold>(hknpManifold *, int);
template void hkString::memCpy16<80>(void *, void const *);
template hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::hkFlags(unsigned short);
template hkInplaceArray<unsigned int, 1024, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<unsigned int, 1024, hkContainerHeapAllocator>::~hkInplaceArray();
template void hkEnum<hknpCollisionCacheType::Enum, unsigned char>::operator=(hknpCollisionCacheType::Enum);
template struct EmitConversion<hkPadSpu<hknpTriangleShape *>, hknpTriangleShape *>;
template struct EmitConversion<hkPadSpu<hknpSolverInfo const *>, hknpSolverInfo const *>;
template struct EmitConversion<hkPadSpu<hknpShapeTagCodec const *>, hknpShapeTagCodec const *>;
template struct EmitConversion<hkPadSpu<unsigned __int64>, unsigned __int64>;
template hknpSolverInfo const * hkPadSpu<hknpSolverInfo const *>::operator->() const;
template hknpShapeTagCodec const * hkPadSpu<hknpShapeTagCodec const *>::operator->() const;
template unsigned int hkPadSpu<unsigned int>::operator++(int);
template void hkPadSpu<unsigned int>::operator+=(unsigned int);
template struct Emit<hkMonitorStream::TimerCommand & (hkMonitorStream::TimerCommand::*)(const hkMonitorStream::TimerCommand &), &hkMonitorStream::TimerCommand::operator+=>;
template unsigned int hkFlags<hknpBodyQuality::FlagsEnum, unsigned short>::anyIsSet(unsigned short) const;
template hknpShapeTagPathEntry * hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::begin();
template int hkFixedInplaceArray<hknpShapeTagPathEntry, 8>::getSize() const;
template struct Emit<unsigned int (*)(unsigned int, unsigned int), &hkMonitorStream::TimerCommand::subtract>;
template unsigned int hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>::valueUnchecked() const;
