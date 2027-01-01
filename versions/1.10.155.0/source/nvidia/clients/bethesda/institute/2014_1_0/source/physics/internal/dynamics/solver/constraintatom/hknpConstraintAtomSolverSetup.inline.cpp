// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintAtomSolverSetup.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpConstraintQueryIn;
class __declspec(dllexport) hknpConstraint;
namespace hknpConstraintAtomSolverSetup { struct __declspec(dllexport) ConstraintState; }
class __declspec(dllexport) hkpVelocityAccumulator;
class __declspec(dllexport) hkpJacobianSchema;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianschema.h"
#include "havok/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/constraintsolver/constraint/hkpconstraintqueryin.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverinfo.h"
#include "havok/source/physics/internal/dynamics/solver/constraintatom/hknpconstraintatomsolversetup.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/source/physics/physics/hknptypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_max2_int_unsigned_int)(int, unsigned int) = &hkMath::max2<int, unsigned int>;
template void hkArrayUtil::construct<hknpConstraintAtomSolverSetup::ConstraintGroup>(hknpConstraintAtomSolverSetup::ConstraintGroup *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hknpConstraintAtomSolverSetup::ConstraintState>(hknpConstraintAtomSolverSetup::ConstraintState *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpConstraintAtomSolverSetup::ConstraintState>(hknpConstraintAtomSolverSetup::ConstraintState *, int, hknpConstraintAtomSolverSetup::ConstraintState const &, hkTrait::TraitBool<1>);
template hkpJacobianSchema * hkAddByteOffset<hkpJacobianSchema>(hkpJacobianSchema *, __int64);
template void hkVector4f::load<4, (hkMathIoMode)1>(hkHalf const *);
template int * hkBlockStream<unsigned char>::Writer::reserve<int>();
template hkpJacobianSchema * hkBlockStream<unsigned char>::Writer::reserve<hkpJacobianSchema>(int);
template hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerTempAllocator>::hkArray();
template hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::hkArrayBase();
template hkEnum<hkpVelocityAccumulator::hkpAccumulatorContext, unsigned char>::hkEnum();
template hkEnum<hkpVelocityAccumulator::hkpAccumulatorType, unsigned char>::hkEnum();
template hkPadSpu<hkpConstraintRuntime *>::hkPadSpu();
template hkPadSpu<hkpViolatedConstraintArray *>::hkPadSpu();
template hkPadSpu<hkpConstraintInstance *>::hkPadSpu();
template hkPadSpu<hkpJacobianSchema *>::hkPadSpu();
template hkPadSpu<void *>::hkPadSpu();
template hkPadSpu<hkpVelocityAccumulator const *>::hkPadSpu();
template hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerTempAllocator>::~hkArray();
template void hkEnum<hkpJacobianSchema::SchemaType, signed char>::operator=(hkpJacobianSchema::SchemaType);
template void hkPadSpu<hkpConstraintRuntime *>::operator=(hkpConstraintRuntime *);
template void hkPadSpu<hkpViolatedConstraintArray *>::operator=(hkpViolatedConstraintArray *);
template void hkPadSpu<hkpConstraintInstance *>::operator=(hkpConstraintInstance *);
template void hkPadSpu<hkpJacobianSchema *>::operator=(hkpJacobianSchema *);
template void hkPadSpu<void *>::operator=(void *);
template void hkPadSpu<hkpVelocityAccumulator const *>::operator=(hkpVelocityAccumulator const *);
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const & hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::operator[](int) const;
template hknpConstraintAtomSolverSetup::ConstraintState & hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::operator[](int);
template hknpConstraintAtomSolverSetup::ConstraintState const & hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::operator[](int) const;
template struct EmitConversion<hkPadSpu<hkpJacobianSchema *>, hkpJacobianSchema *>;
template hkResult hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize(hkMemoryAllocator &, int, hknpConstraintAtomSolverSetup::ConstraintState const &);
template hknpConstraintAtomSolverSetup::ConstraintGroup * hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::begin();
template hknpConstraintAtomSolverSetup::ConstraintState * hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::begin();
template void hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerTempAllocator>::clearAndDeallocate();
template hknpConstraintAtomSolverSetup::ConstraintGroup * hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::expandByUnchecked(int);
template hknpConstraintAtomSolverSetup::ConstraintState * hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::expandByUnchecked(int);
template int hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::getSize() const;
template int hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::getSize() const;
template hkBool hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::isEmpty() const;
template hkResult hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerTempAllocator>::reserve(int);
template void hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerTempAllocator>::setSize(int, hknpConstraintAtomSolverSetup::ConstraintState const &);
template hkpConstraintRuntime * hkPadSpu<hkpConstraintRuntime *>::val() const;
template hkpJacobianSchema * hkPadSpu<hkpJacobianSchema *>::val() const;
template unsigned short hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::valueUnchecked() const;
