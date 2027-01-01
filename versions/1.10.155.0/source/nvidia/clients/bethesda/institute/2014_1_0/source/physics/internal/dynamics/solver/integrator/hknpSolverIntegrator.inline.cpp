// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverIntegrator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkMxVectorf_Implementation::addMulSH<2>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulSH<3>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulSH<4>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template unsigned int hkVector4f::allEqualZero<3>(hkSimdFloat32 const &) const;
template struct Emit<void (*)(const hkSimdFloat32 *, const hkSimdFloat32 *, hkVector4fComparison *), &hkMxRealf_Implementation::compareGreaterThanHR<1>>;
template void hkMxRealf_Implementation::compareGreaterThanHR<2>(hkSimdFloat32 const *, hkSimdFloat32 const *, hkVector4fComparison *);
template void hkMxRealf_Implementation::compareGreaterThanHR<3>(hkSimdFloat32 const *, hkSimdFloat32 const *, hkVector4fComparison *);
template void hkMxRealf_Implementation::compareGreaterThanHR<4>(hkSimdFloat32 const *, hkSimdFloat32 const *, hkVector4fComparison *);
template void hkMxVectorf<4>::gather<32>(hkVector4f const *__restrict);
template void hkMxVectorf<4>::gatherWithOffset<0>(void const **const);
template void hkMxRealf<4>::gatherWithOffset<16>(void const **const);
template void hkMxVectorf<4>::gatherWithOffset<16>(void const **const);
template void hkMxRealf<4>::gatherWithOffset<20>(void const **const);

#ifdef BETAVERSION
template void hkMxVectorf_Implementation::addMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template void hkMxRealf<4>::gatherWithOffset<24>(void const **const);
template void hkMxRealf<4>::gatherWithOffset<28>(void const **const);
#endif
