// The inline functions and templates of headers that the original's compiler wrote out for hkpSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkp1Lin2AngJacobian;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix6f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/constraint/chain/hkpchainconstraintinfo.h"
#include "havok/physics/constraintsolver/constraint/chain/hkppoweredchainsolverutil.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianschema.h"
#include "havok/physics/constraintsolver/solve/fpu/hkpfpusolverinternal.h"
#include "havok/physics/constraintsolver/solve/hkpsolverinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverelemtemp.h"
#include "havok/source/physics/constraintsolver/solve/hkpsolverinfo.h"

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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
void (*phkMath_prefetch128)(const void *) = &hkMath::prefetch128;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkSolver::applyAngularImpulse<hkpVelocityAccumulator>(hkSimdFloat32 const &, hkp2AngJacobian const &, hkpVelocityAccumulator *__restrict, hkpVelocityAccumulator *__restrict, hkpSolverElemTemp *__restrict);
template void hkSolver::applyImpulse2Lin2Ang<hkpVelocityAccumulator>(hkSimdFloat32 const &, hkp2Lin2AngJacobian const &, hkpVelocityAccumulator *__restrict, hkpVelocityAccumulator *__restrict, hkpSolverElemTemp *__restrict);
template void hkSolver::applyLinearImpulse<hkpVelocityAccumulator>(hkVector4f const &, hkVector4f const &, hkVector4f const &, hkpVelocityAccumulator *__restrict, hkpVelocityAccumulator *__restrict);
template void hkSolver::applyLocalAngularImpulse<hkpVelocityAccumulator>(hkVector4f const &, hkVector4f const &, hkpVelocityAccumulator *__restrict, hkpVelocityAccumulator *__restrict);
template hkSimdFloat32 hkp1Lin2AngJacobian::computeDiag<hkpVelocityAccumulator *__restrict>(hkVector4f const &, hkVector4f const &, hkVector4f const &, hkpVelocityAccumulator *const __restrict &, hkpVelocityAccumulator *const __restrict &);
template void hkArrayUtil::construct<hkpConstraintChainMatrixTriple>(hkpConstraintChainMatrixTriple *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkp1Lin2AngJacobian>(hkp1Lin2AngJacobian *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpConstraintChainMatrixTriple>(hkpConstraintChainMatrixTriple *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkp1Lin2AngJacobian>(hkp1Lin2AngJacobian *, int, hkTrait::TraitBool<0>);
template hkSimdFloat32 hkSolver::getAngularDv0<hkpVelocityAccumulator, hkpSolverInfo>(hkp2AngJacobian const &, hkpVelocityAccumulator const *__restrict, hkpVelocityAccumulator const *__restrict, hkpSolverInfo const &);
template hkSimdFloat32 hkSolver::getDv2Lin2Ang<hkpVelocityAccumulator, hkpSolverInfo>(hkp2Lin2AngJacobian const &, hkpVelocityAccumulator const *__restrict, hkpVelocityAccumulator const *__restrict, hkpSolverInfo const &);
template hkpConstraintChainMatrix6Triple * hkAddByteOffset<hkpConstraintChainMatrix6Triple>(hkpConstraintChainMatrix6Triple *, __int64);
template hkpConstraintChainMatrixTriple * hkAddByteOffset<hkpConstraintChainMatrixTriple>(hkpConstraintChainMatrixTriple *, __int64);
template hkp1Lin2AngJacobian * hkAddByteOffset<hkp1Lin2AngJacobian>(hkp1Lin2AngJacobian *, __int64);
template hkp2AngJacobian * hkAddByteOffset<hkp2AngJacobian>(hkp2AngJacobian *, __int64);

template hkpJacobianSchema const * hkAddByteOffsetConst<hkpJacobianSchema>(hkpJacobianSchema const *, __int64);
template hkpConstraintChainMatrixTriple * hkAllocateStack<hkpConstraintChainMatrixTriple>(int, char const *);
template hkp1Lin2AngJacobian * hkAllocateStack<hkp1Lin2AngJacobian>(int, char const *);
template void hkDeallocateStack<hkpConstraintChainMatrixTriple>(hkpConstraintChainMatrixTriple *, int);
template void hkDeallocateStack<hkp1Lin2AngJacobian>(hkp1Lin2AngJacobian *, int);
template hkpVelocityAccumulator * hkSelect<hkpVelocityAccumulator>(int, hkpVelocityAccumulator *, hkpVelocityAccumulator *);
template struct Emit<void (hkVector4f::*)(const hkVector4f &), &hkVector4f::setNeg<2>>;
template hkArray<hkpConstraintChainMatrixTriple, hkContainerHeapAllocator>::hkArray();
template hkArray<hkp1Lin2AngJacobian, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpConstraintChainMatrixTriple>::hkArrayBase();
template hkArrayBase<hkp1Lin2AngJacobian>::hkArrayBase();
template hkLocalArray<hkpConstraintChainMatrixTriple>::hkLocalArray(int);
template hkLocalArray<hkp1Lin2AngJacobian>::hkLocalArray(int);
template hkPadSpu<hkp3dAngularMotorSolverInfo *>::hkPadSpu();
template hkPadSpu<hkpConstraintChainMatrix6Triple *>::hkPadSpu();
template hkPadSpu<hkVector8f *>::hkPadSpu();
template hkPadSpu<hkp1Lin2AngJacobian *>::hkPadSpu();
template hkPadSpu<hkp2AngJacobian *>::hkPadSpu();
template hkPadSpu<hkpVelocityAccumulator *>::hkPadSpu();
template hkPadSpu<hkpVelocityAccumulatorOffset *>::hkPadSpu();
template hkArray<hkpConstraintChainMatrixTriple, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkp1Lin2AngJacobian, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpConstraintChainMatrixTriple>::~hkArrayBase();
template hkArrayBase<hkp1Lin2AngJacobian>::~hkArrayBase();
template hkLocalArray<hkpConstraintChainMatrixTriple>::~hkLocalArray();
template hkLocalArray<hkp1Lin2AngJacobian>::~hkLocalArray();
template void hkPadSpu<hkp3dAngularMotorSolverInfo *>::operator=(hkp3dAngularMotorSolverInfo *);
template void hkPadSpu<hkpConstraintChainMatrix6Triple *>::operator=(hkpConstraintChainMatrix6Triple *);
template void hkPadSpu<hkVector8f *>::operator=(hkVector8f *);
template void hkPadSpu<hkp1Lin2AngJacobian *>::operator=(hkp1Lin2AngJacobian *);
template void hkPadSpu<hkp2AngJacobian *>::operator=(hkp2AngJacobian *);
template void hkPadSpu<hkpVelocityAccumulator *>::operator=(hkpVelocityAccumulator *);
template void hkPadSpu<hkpVelocityAccumulatorOffset *>::operator=(hkpVelocityAccumulatorOffset *);
template hkBool hkEnum<hkpVelocityAccumulator::hkpAccumulatorType, unsigned char>::operator==(hkpVelocityAccumulator::hkpAccumulatorType) const;
template struct EmitConversion<hkEnum<hkpVelocityAccumulator::hkpAccumulatorType, unsigned char>, hkpVelocityAccumulator::hkpAccumulatorType>;
template struct EmitConversion<hkPadSpu<hkp3dAngularMotorSolverInfo *>, hkp3dAngularMotorSolverInfo *>;
template struct EmitConversion<hkPadSpu<hkpConstraintChainMatrix6Triple *>, hkpConstraintChainMatrix6Triple *>;
template struct EmitConversion<hkPadSpu<hkVector8f *>, hkVector8f *>;
template struct EmitConversion<hkPadSpu<hkp1Lin2AngJacobian *>, hkp1Lin2AngJacobian *>;
template struct EmitConversion<hkPadSpu<hkp2AngJacobian *>, hkp2AngJacobian *>;
template struct EmitConversion<hkPadSpu<hkpVelocityAccumulatorOffset *>, hkpVelocityAccumulatorOffset *>;
template void hkArrayBase<hkpConstraintChainMatrixTriple>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkp1Lin2AngJacobian>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkpConstraintChainMatrixTriple>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkp1Lin2AngJacobian>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkpConstraintChainMatrixTriple>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkp1Lin2AngJacobian>::_setSize(hkMemoryAllocator &, int);
template hkpConstraintChainMatrixTriple * hkArrayBase<hkpConstraintChainMatrixTriple>::begin();
template hkp1Lin2AngJacobian * hkArrayBase<hkp1Lin2AngJacobian>::begin();
template void hkArrayBase<hkpConstraintChainMatrixTriple>::clear();
template void hkArrayBase<hkp1Lin2AngJacobian>::clear();
template void hkArray<hkpConstraintChainMatrixTriple, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkp1Lin2AngJacobian, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkpConstraintChainMatrixTriple>::getCapacity() const;
template int hkArrayBase<hkp1Lin2AngJacobian>::getCapacity() const;
template void hkArray<hkpConstraintChainMatrixTriple, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkp1Lin2AngJacobian, hkContainerHeapAllocator>::setSize(int);
template hkBool hkLocalArray<hkpConstraintChainMatrixTriple>::wasReallocated() const;
template hkBool hkLocalArray<hkp1Lin2AngJacobian>::wasReallocated() const;
