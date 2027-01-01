// The inline functions and templates of headers that the original's compiler wrote out for hclSimulateOperatorCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSimClothInstance;
class __declspec(dllexport) hclConvexHeightFieldShape;
class __declspec(dllexport) hclCollidable;
class __declspec(dllexport) hclClothData;

#include <xmmintrin.h>
#include "havok/cloth/cloth/collide/shape/convexheightfield/hclconvexheightfieldshape.h"
#include "havok/cloth/cloth/collide/shape/hclshape.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/action/hclaction.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisionconvexes.h"
#include "havok/source/cloth/cloth/collide/collisiontriangles/hclcollisiontriangles.h"
#include "havok/source/cloth/cloth/collide/hclcollidable.h"
#include "havok/source/cloth/cloth/operator/simulate/hclsimulateoperator.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_pow)(const float, const float) = &hkMath::pow;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
__int64 (*phkMath_abs___int64)(__int64) = &hkMath::abs<__int64>;
template hclCollidable * hkAllocate<hclCollidable>(int, int);
template hclSimulateOperator::ParticleInterpolation * hkAllocateStack<hclSimulateOperator::ParticleInterpolation>(int, char const *);
template void hkDeallocateStack<hclSimulateOperator::ParticleInterpolation>(hclSimulateOperator::ParticleInterpolation *, int);
template hkFixedArray<hclSimulateOperator::ParticleInterpolation>::hkFixedArray();
template hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::hkLocalBuffer(int, char const *);
template hkPadSpu<hclSimulateOperator::ParticleInterpolation *>::hkPadSpu();
template hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::~hkLocalBuffer();
template void hkPadSpu<hclSimulateOperator::ParticleInterpolation *>::operator=(hclSimulateOperator::ParticleInterpolation *);
template hkBool hkEnum<hclShapeType, int>::operator==(hclShapeType) const;
template hclAction const *const & hkArrayBase<hclAction const *>::operator[](int) const;
template hclSimulateOperator::ParticleInterpolation & hkFixedArray<hclSimulateOperator::ParticleInterpolation>::operator[](int);
template struct EmitConversion<hkPadSpu<hclSimulateOperator::ParticleInterpolation *>, hclSimulateOperator::ParticleInterpolation *>;
template hclCollisionConvexes::Convex const * hkArrayBase<hclCollisionConvexes::Convex>::begin() const;
template hclCollisionTriangles::Triangle const * hkArrayBase<hclCollisionTriangles::Triangle>::begin() const;
template hclCollisionConvexes::Convex const * hkArrayBase<hclCollisionConvexes::Convex>::end() const;
template int hkArrayBase<hclCollisionTriangles::Triangle>::getSize() const;
template hclSimulateOperator::ParticleInterpolation * hkPadSpu<hclSimulateOperator::ParticleInterpolation *>::val() const;
