// The inline functions and templates of headers that the original's compiler wrote out for hclBendStiffnessConstraintSetMxCpu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/cloth/cloth/constraint/bendstiffness/hclbendstiffnessconstraintsetmx.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMath_forcePrefetch_512)(const void *) = &hkMath::forcePrefetch<512>;
template struct Emit<void (*)(hkSimdFloat32 *, const hkSimdFloat32 *), &hkMxRealf_Implementation::addHR<1>>;
template void hkMxRealf_Implementation::addHR<2>(hkSimdFloat32 *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::addHR<3>(hkSimdFloat32 *, hkSimdFloat32 const *);
template void hkMxRealf_Implementation::addHR<4>(hkSimdFloat32 *, hkSimdFloat32 const *);
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 *, const hkVector4f *), &hkMxVectorf_Implementation::addMulSHR2<1>>;
template void hkMxVectorf_Implementation::addMulSHR2<2>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template void hkMxVectorf_Implementation::addMulSHR2<3>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template void hkMxVectorf_Implementation::addMulSHR2<4>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template hclBendStiffnessConstraintSetMx::Batch const * hkAddByteOffsetConst<hclBendStiffnessConstraintSetMx::Batch>(hclBendStiffnessConstraintSetMx::Batch const *, __int64);
template void hkMxVectorf_Implementation::mulMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setConstH<1>>;
template void hkMxVectorf_Implementation::setConstH<2>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::setConstH<3>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::setConstH<4>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf<4>::setConstant<3>();
template void hkMxVectorf_Implementation::setCrossH<4>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMulH<4>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template hkArray<hclBendStiffnessConstraintSetMx::Batch, hkContainerHeapAllocator>::hkArray();
template hkArray<hclBendStiffnessConstraintSetMx::Single, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::hkArrayBase();
template hkArrayBase<hclBendStiffnessConstraintSetMx::Single>::hkArrayBase();
template void hkMxRealf<4>::add(hkMxRealf<4> const &);
template void hkMxVectorf<4>::addMul(hkMxRealf<4> const &, hkMxVectorf<4> const &);
template hclBendStiffnessConstraintSetMx::Batch const * hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::begin() const;
template int hkArrayBase<hclBendStiffnessConstraintSetMx::Batch>::getSize() const;
template void hkMxVectorf<4>::mul(hkMxVectorf<4> const &);
template void hkMxVectorf<4>::setDiv(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
template void hkMxVectorf<4>::setMul(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
