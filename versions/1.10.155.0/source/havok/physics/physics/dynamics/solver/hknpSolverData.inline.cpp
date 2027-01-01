// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpMxJacobianSorter;
class __declspec(dllexport) hknpSingleThreadedSolverData;
class __declspec(dllexport) hknpSolverData;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpmxjacobiansorter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

template void hkArrayUtil::destruct<hknpCsAtomJacRange>(hknpCsAtomJacRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCsContactJacRange>(hknpCsContactJacRange *, int, hkTrait::TraitBool<0>);
template hkArray<hknpSolverData::ThreadData, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpCsAtomJacRange, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpSolverData::ThreadData>::hkArrayBase();
template hkArrayBase<hknpCsAtomJacRange>::hkArrayBase();
template hkArrayBase<hknpCsContactJacRange>::hkArrayBase();
template hkArray<hknpCsAtomJacRange, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpSolverData::ThreadData>::~hkArrayBase();
template hkArrayBase<hknpCsAtomJacRange>::~hkArrayBase();
template hkArrayBase<hknpCsContactJacRange>::~hkArrayBase();
template hknpGrid<hknpCsAtomJacRange>::~hknpGrid();
template hknpGrid<hknpCsContactJacRange>::~hknpGrid();
template bool hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>::operator==(hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>) const;
template void hkArrayBase<hknpCsAtomJacRange>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpCsContactJacRange>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hknpSolverData::ThreadData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpCsAtomJacRange>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpCsContactJacRange>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpCsAtomJacRange>::clear();
template void hkArrayBase<hknpCsContactJacRange>::clear();
template void hkArray<hknpCsAtomJacRange, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpSolverData::ThreadData>::getCapacity() const;
template int hkArrayBase<hknpCsAtomJacRange>::getCapacity() const;
template int hkArrayBase<hknpCsContactJacRange>::getCapacity() const;
