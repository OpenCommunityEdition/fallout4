// The inline functions and templates of headers that the original's compiler wrote out for hkpWeldingUtility.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 *, const hkVector4f *), &hkMxVectorf_Implementation::addMulSHR2<1>>;
template void hkMxVectorf_Implementation::addMulSHR2<2>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template void hkMxVectorf_Implementation::addMulSHR2<3>(hkVector4f *, hkSimdFloat32 const *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::addSH<1>>;
template void hkMxVectorf_Implementation::addSH<2>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::addSH<3>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf<3>::dot<3>(hkMxVectorf<3> const &, hkMxRealf<3> &) const;
template hkVector4f const & hkMxVectorf<3>::getVector<1>() const;
#endif
