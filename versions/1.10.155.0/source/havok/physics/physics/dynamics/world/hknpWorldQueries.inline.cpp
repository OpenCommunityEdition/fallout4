// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldQueries.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/broadphase/hknpbroadphase.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/shape/hknpshapequeryinterface.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkInplaceArray<hknpBodyId, 256, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hknpBodyId, 256, hkContainerHeapAllocator>::~hkInplaceArray();
template hknpShapeTagCodec * hkRefPtr<hknpShapeTagCodec>::operator->() const;
