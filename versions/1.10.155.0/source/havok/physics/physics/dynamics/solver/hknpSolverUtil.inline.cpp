// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCsJacGridSchedulerInfo;
class __declspec(dllexport) hknpCsAbstractJacGrid;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

template hkInplaceArray<unsigned char, 3, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkPadSpu<hknpDeactivationState *>::hkPadSpu<hknpDeactivationState *>();
template hkPadSpu<hknpIdxRange *>::hkPadSpu<hknpIdxRange *>();
template hkPadSpu<hknpCsAbstractJacGrid *>::hkPadSpu<hknpCsAbstractJacGrid *>();
template hkPadSpu<hknpSolverSumVelocity *>::hkPadSpu<hknpSolverSumVelocity *>();
template hkPadSpu<hknpBodyId const *>::hkPadSpu<hknpBodyId const *>();
template hkPadSpu<hkBool>::hkPadSpu<hkBool>();
template hkInplaceArray<unsigned char, 3, hkContainerHeapAllocator>::~hkInplaceArray<unsigned char, 3, hkContainerHeapAllocator>();
template void hkPadSpu<hknpIdxRange *>::operator=(hknpIdxRange *);
template void hkPadSpu<hknpSolverSumVelocity *>::operator=(hknpSolverSumVelocity *);
template void hkPadSpu<hkBool>::operator=(hkBool);
template void hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int>::andWith(int);
template hknpDeactivationState * hkArrayBase<hknpDeactivationState>::begin();
template int hkArrayBase<hknpCsAtomJacRange>::getSize() const;
template int hkArrayBase<hknpCsContactJacRange>::getSize() const;
template void hkFlags<hknpCsJacGridSchedulerInfo::FlagBits, int>::orWith(int);
