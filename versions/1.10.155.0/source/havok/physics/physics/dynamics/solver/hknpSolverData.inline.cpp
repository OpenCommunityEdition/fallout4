// The inline functions and templates of headers that the original's compiler wrote out for hknpSolverData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpAddContactConstraintRangeCommand;
class __declspec(dllexport) hknpConstraint;
class __declspec(dllexport) hknpMxJacobianSorter;
class __declspec(dllexport) hknpSolverData;
class __declspec(dllexport) hknpSingleThreadedSolverData;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactjacobian.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpcollisionpair.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpmxjacobiansorter.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/constraint/data/hkpconstraintdata.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

unsigned char (*phkMath_max2_unsigned_char_unsigned_char)(unsigned char, unsigned char) = &hkMath::max2<unsigned char, unsigned char>;
template void hkArrayUtil::construct<hknpSolverData::ThreadData>(hknpSolverData::ThreadData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpCsAtomJacRange>(hknpCsAtomJacRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpCsContactJacRange>(hknpCsContactJacRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpSolverData::ThreadData>(hknpSolverData::ThreadData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCsAtomJacRange>(hknpCsAtomJacRange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hknpCsContactJacRange>(hknpCsContactJacRange *, int, hkTrait::TraitBool<0>);
template hkArray<hknpSolverData::ThreadData, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpCsAtomJacRange, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpSolverData::ThreadData>::hkArrayBase();
template hkArrayBase<hknpCsAtomJacRange>::hkArrayBase();
template hkArrayBase<hknpCsContactJacRange>::hkArrayBase();
template hkBlockStream<unsigned char>::hkBlockStream();
template hkBlockStream<hknpCollisionPair>::hkBlockStream();
template hkEnum<hkpConstraintData::ConstraintType, unsigned char>::hkEnum();
template hkFlags<hknpConstraint::FlagsEnum, unsigned char>::hkFlags();
template hkRefPtr<hkpConstraintData>::hkRefPtr();
template hknpGrid<hknpCsAtomJacRange>::hknpGrid();
template hknpGrid<hknpCsContactJacRange>::hknpGrid();
template hkArray<hknpSolverData::ThreadData, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpCsAtomJacRange, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpSolverData::ThreadData>::~hkArrayBase();
template hkArrayBase<hknpCsAtomJacRange>::~hkArrayBase();
template hkArrayBase<hknpCsContactJacRange>::~hkArrayBase();
template hkBlockStream<hknpCollisionPair>::~hkBlockStream();
template hknpGrid<hknpCsAtomJacRange>::~hknpGrid();
template hknpGrid<hknpCsContactJacRange>::~hknpGrid();
template bool hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>::operator==(hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant>) const;
template void hkArrayBase<hknpSolverData::ThreadData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpCsAtomJacRange>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpCsContactJacRange>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkSignal2<hknpWorld *, hknpConstraint *>::_fire(hknpWorld *, hknpConstraint *);
template hkResult hkArrayBase<hknpSolverData::ThreadData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpCsAtomJacRange>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpCsContactJacRange>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpSolverData::ThreadData>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hknpCsAtomJacRange>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hknpCsContactJacRange>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hknpSolverData::ThreadData>::clear();
template void hkArrayBase<hknpCsAtomJacRange>::clear();
template void hkArrayBase<hknpCsContactJacRange>::clear();
template void hkArray<hknpSolverData::ThreadData, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpCsAtomJacRange, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::clearAndDeallocate();
template void hknpGrid<hknpCsAtomJacRange>::clearGrid();
template void hknpGrid<hknpCsContactJacRange>::clearGrid();
template void hkSignal2<hknpWorld *, hknpConstraint *>::fire(hknpWorld *, hknpConstraint *);
template int hkArrayBase<hknpSolverData::ThreadData>::getCapacity() const;
template int hkArrayBase<hknpCsAtomJacRange>::getCapacity() const;
template int hkArrayBase<hknpCsContactJacRange>::getCapacity() const;
template void hkArray<hknpSolverData::ThreadData, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hknpCsAtomJacRange, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::setSize(int);
template void hknpGrid<hknpCsAtomJacRange>::setSize(int);
template void hknpGrid<hknpCsContactJacRange>::setSize(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hknpMxContactSolverSetup::BuildContactInput(); }
#pragma inline_depth()
