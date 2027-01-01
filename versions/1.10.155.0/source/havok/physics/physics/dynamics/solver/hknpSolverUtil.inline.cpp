// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCsAbstractJacGrid;
class __declspec(dllexport) hknpDeactivationManager;
class __declspec(dllexport) hknpCsJacGridSchedulerInfo;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.inl"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverutil.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/intspaceutil/hkintspaceutil.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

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

template void hkMxVectorf<4>::dot<3>(hkMxSinglef<4> const &, hkMxRealf<4> &) const;
template void hknpCsAbstractJacGrid::init<hknpCsAtomJacGrid>(hknpCsAtomJacGrid &);
template void hknpCsAbstractJacGrid::init<hknpCsContactJacGrid>(hknpCsContactJacGrid &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f &, const hkVector4f *), &hkMxVectorf_Implementation::setCrossRSH<1>>;
template void hkMxVectorf_Implementation::setCrossRSH<2>(hkVector4f *, hkVector4f const &, hkVector4f const *);
template void hkMxVectorf_Implementation::setCrossRSH<3>(hkVector4f *, hkVector4f const &, hkVector4f const *);
template void hkMxVectorf_Implementation::setCrossRSH<4>(hkVector4f *, hkVector4f const &, hkVector4f const *);
template void hkMxVectorf_Implementation::setSubSH<2>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setSubSH<3>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template void hkMxVectorf_Implementation::setSubSH<4>(hkVector4f *, hkVector4f const *, hkVector4f const &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::subMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::subMXV_MXV_MXV<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::subMXV_MXV_MXV<3>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::subMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template hkInplaceArray<unsigned char, 3, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkPadSpu<hknpDeactivationState *>::hkPadSpu();
template hkPadSpu<hknpIdxRange *>::hkPadSpu();
template hkPadSpu<hknpCsAbstractJacGrid *>::hkPadSpu();
template hkPadSpu<hknpSolverSumVelocity *>::hkPadSpu();
template hkPadSpu<hknpBodyId const *>::hkPadSpu();
template hkPadSpu<hkIntSpaceUtil const *>::hkPadSpu();
template hkPadSpu<hknpConstraint const *>::hkPadSpu();
template hkPadSpu<hknpSpaceSplitter const *>::hkPadSpu();
template hkPadSpu<hkBool>::hkPadSpu();
template hkInplaceArray<unsigned char, 3, hkContainerHeapAllocator>::~hkInplaceArray();
template void hkPadSpu<hknpIdxRange *>::operator=(hknpIdxRange *);
template void hkPadSpu<hknpSolverSumVelocity *>::operator=(hknpSolverSumVelocity *);
template void hkPadSpu<hkIntSpaceUtil const *>::operator=(hkIntSpaceUtil const *);
template void hkPadSpu<hknpSpaceSplitter const *>::operator=(hknpSpaceSplitter const *);
template void hkPadSpu<hkBool>::operator=(hkBool);
template hknpCsAtomJacRange & hknpGrid<hknpCsAtomJacRange>::operator[](int);
template struct EmitConversion<hkPadSpu<hknpSpaceSplitterData *>, hknpSpaceSplitterData *>;
template void hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int>::andWith(int);
template void hkMxVectorf_Implementation::dotHSingle<1, 3>::apply(hkVector4f const *, hkVector4f const &, hkSimdFloat32 *);
template void hkMxVectorf_Implementation::dotHSingle<2, 3>::apply(hkVector4f const *, hkVector4f const &, hkSimdFloat32 *);
template void hkMxVectorf_Implementation::dotHSingle<3, 3>::apply(hkVector4f const *, hkVector4f const &, hkSimdFloat32 *);
template void hkMxVectorf_Implementation::dotHSingle<4, 3>::apply(hkVector4f const *, hkVector4f const &, hkSimdFloat32 *);
template hknpDeactivationState * hkArrayBase<hknpDeactivationState>::begin();
template int hkArrayBase<hknpCsAtomJacRange>::getSize() const;
template int hkArrayBase<hknpCsContactJacRange>::getSize() const;
template int hknpGrid<hknpCsAtomJacRange>::getSize();
template int hknpGrid<hknpCsContactJacRange>::getSize();
template void hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int>::orWith(int);
template void hkMxVectorf<4>::setSub(hkMxVectorf<4> const &, hkMxSinglef<4> const &);
template struct Emit<void (hkMxRealf<4>::*)(hkVector4f &) const, &hkMxRealf<4>::storePacked>;
template void hkMxVectorf<4>::sub(hkMxVectorf<4> const &);
