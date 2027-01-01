// The inline functions and templates of headers that the original's compiler wrote out for hknpMxContactSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolver.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::addMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::addMXV_MXV_MXV<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::addMXV_MXV_MXV<3>(hkVector4f *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::addMulH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f &, const hkVector4f &), &hkMxVectorf_Implementation::addMulMX_SS<1>>;
template void hkMxVectorf_Implementation::addMulMX_SS<2>(hkVector4f *, hkVector4f const &, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulMX_SS<3>(hkVector4f *, hkVector4f const &, hkVector4f const &);
template void hkMxVectorf_Implementation::addMulMX_SS<4>(hkVector4f *, hkVector4f const &, hkVector4f const &);
template void hkMxVectorf<1>::dot<3>(hkMxVectorf<1> const &, hkMxRealf<1> &) const;
template hkVector4f const & hkMatrix4f::getColumn<3>() const;
template hkVector4f const & hkVector4f::getConstant<4>();
template hkVector4f const & hkVector4f::getConstant<47>();
template void hkMxVectorf<3>::getVector<1>(hkVector4f &) const;
template void hkMxVectorf<3>::getVector<2>(hkVector4f &) const;
template hkVector4f const & hkMxVectorf<1>::getVector<0>() const;
template void hkMxVectorf<1>::getVector<0>(hkVector4f &) const;
template void hkMxVectorf<3>::getVector<0>(hkVector4f &) const;
template hknpContactSolverTemp * hkAddByteOffset<hknpContactSolverTemp>(hknpContactSolverTemp *, __int64);
template hkHalf * hkAddByteOffset<hkHalf>(hkHalf *, __int64);
template void hkMxVectorf<1>::horizontalAdd<3>(hkSimdFloat32 &) const;
template void hkMxVectorf<1>::horizontalAdd<3>(hkVector4f &) const;
template void hkMxVectorf<4>::horizontalAdd<3>(hkVector4f &) const;
template void hkMxVectorf<1>::horizontalAdd<4>(hkVector4f &) const;
template void hkMxVectorf<3>::horizontalAdd<4>(hkVector4f &) const;
template hkSimdFloat32 const hkVector4f::horizontalMax<1>() const;
template void hkVector4f::load<1>(float const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::mulMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::mulSH<2>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::mulSH<3>(hkVector4f *, hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 *), &hkMxVectorf_Implementation::mulSHR<1>>;
template struct Emit<void (*)(const hkVector4f *, hkVector4f &), &hkMxVectorf_Implementation::reduceAddH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setAddH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setAddMulH<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setAddMulS2H<1>>;
template void hkMxVectorf_Implementation::setAddMulS2H<2>(hkVector4f *, hkVector4f const *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAddMulS2H<3>(hkVector4f *, hkVector4f const *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAddMulS2H<4>(hkVector4f *, hkVector4f const *, hkVector4f const *, hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkSimdFloat32 &), &hkMxVectorf_Implementation::setBCH<1>>;
template struct Emit<void (*)(hkSimdFloat32 *, const hkVector4f &), &hkMxRealf_Implementation::setBCHR<1>>;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setCrossH<1>>;
template void hkVector4f::setHorizontalAdd<3>(hkVector4f const &);
template void hkVector4f::setHorizontalAdd<4>(hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setMulH<1>>;
template void hkMxVectorf_Implementation::setMulH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMulH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMulSH<2>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setMulSH<3>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setMulSH<4>(hkVector4f *, hkVector4f const *, hkVector4f const &);
