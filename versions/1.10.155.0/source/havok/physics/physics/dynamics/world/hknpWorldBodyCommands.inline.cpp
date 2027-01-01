// The inline functions and templates of headers that the original's compiler wrote out for hknpWorldBodyCommands.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkMassProperties;
class __declspec(dllexport) hknpApiCommand;
struct __declspec(dllexport) hknpApplyAngularImpulseCommand;
struct __declspec(dllexport) hknpApplyLinearImpulseCommand;
struct __declspec(dllexport) hknpApplyPointImpulseCommand;
struct __declspec(dllexport) hknpBodyQualityId;
struct __declspec(dllexport) hknpEnableBodyDeactivationCommand;
struct __declspec(dllexport) hknpMotionId;
struct __declspec(dllexport) hknpMotionPropertiesId;
struct __declspec(dllexport) hknpRebuildBodyCollisionCachesCommand;
struct __declspec(dllexport) hknpReintegrateBodyCommand;
struct __declspec(dllexport) hknpSetBodyAngularVelocityCommand;
struct __declspec(dllexport) hknpSetBodyCenterOfMassCommand;
struct __declspec(dllexport) hknpSetBodyCollisionFilterInfoCommand;
struct __declspec(dllexport) hknpSetBodyCollisionLookAheadDistanceCommand;
struct __declspec(dllexport) hknpSetBodyLinearVelocityCommand;
struct __declspec(dllexport) hknpSetBodyMassCommand;
struct __declspec(dllexport) hknpSetBodyMaterialCommand;
struct __declspec(dllexport) hknpSetBodyMotionCommand;
struct __declspec(dllexport) hknpSetBodyMotionPropertiesCommand;
struct __declspec(dllexport) hknpSetBodyQualityCommand;
struct __declspec(dllexport) hknpSetBodyShapeCommand;
struct __declspec(dllexport) hknpSetBodyVelocityCommand;
struct __declspec(dllexport) hknpSetPointVelocityCommand;
struct __declspec(dllexport) hknpUpdateBodyCollisionCachesCommand;
struct __declspec(dllexport) hknpUpdateBodyFlagsCommand;
struct __declspec(dllexport) hkResult;
struct __declspec(dllexport) hknpMaterialId;
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hknpMotion;
class __declspec(dllexport) hkQuaternionf;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hknpMotionUtil;
struct __declspec(dllexport) hkAabb16;
class __declspec(dllexport) hknpBodyManager;
class __declspec(dllexport) hknpBody;
class __declspec(dllexport) hknpBodyQualityLibrary;
class __declspec(dllexport) hknpShape;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hknpDeactivationManager;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hkHalf;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkpackedvector3.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/physics/physics/collide/broadphase/hknpbroadphase.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionutil.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/world/commands/hknpcommands.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/hknptypes.h"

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
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
float (*phkMath_asin)(const float) = &hkMath::asin;
unsigned short (*phkMath_min2_unsigned_short_int)(unsigned short, int) = &hkMath::min2<unsigned short, int>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template unsigned int hkVector4f::allExactlyEqualZero<3>() const;
template void hkCheckDeterminismUtil::checkMtCrc<hkQuaternionf>(int, hkQuaternionf const *, int, int *);
template void hkCheckDeterminismUtil::checkMtCrc<hkTransformf>(int, hkTransformf const *, int, int *);
template void hkCheckDeterminismUtil::checkMtCrc<hkVector4f>(int, hkVector4f const *, int, int *);
template void hkCheckDeterminismUtil::checkMtCrc<hknpMotion>(int, hknpMotion const *, int, int *);
template void hkArrayUtil::construct<hknpBodyManager::ScheduledBodyChange>(hknpBodyManager::ScheduledBodyChange *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hknpBodyIdPair>(hknpBodyIdPair *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> *, int, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpBodyIdPair>(hknpBodyIdPair *, int, hknpBodyIdPair const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpBodyIdPair>(hknpBodyIdPair *, int, hkTrait::TraitBool<1>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<2>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<36>();
template hkVector4f const & hkVector4f::getConstant<49>();
template hkSimdFloat32 const hkVector4f::lengthInverse<4, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>() const;
template void hkVector4f::load<4>(float const *);
template void hkIntVector::loadNotAligned<2>(unsigned int const *);
template struct Emit<float (*)(float, float), &hkMath::min2<float, float>>;
template void hkQuaternionf::normalize<(hkMathAccuracyMode)1, (hkMathNegSqrtMode)0>();
template void hkVector4f::normalize<4, (hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>();
template void hkQuaternionf::normalize<(hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>();
template struct Emit<void (hkVector4f::*)(const hkSimdFloat32 &), &hkVector4f::setComponent<3>>;
template void hkVector4f::setReciprocal<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)4>(hkVector4f const &);
template hkSimdFloat32 const hkSimdFloat32::sqrtInverse<(hkMathAccuracyMode)0, (hkMathNegSqrtMode)1>() const;
template void hkVector4f::store<3>(hkHalf *) const;
template void hkVector4f::store<4, (hkMathIoMode)2, (hkMathRoundingMode)2>(hkHalf *) const;
template hkArray<hknpBodyId, hkContainerHeapAllocator>::hkArray(hknpBodyId *, int, int);
template hkArrayBase<hknpBodyId>::hkArrayBase(hknpBodyId *, int, int);
template hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::hkFlags(unsigned short);
template hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::hkFlags();
template hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::hkHandle();
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::hkHandle(int);
template hkInplaceArray<hknpBodyId, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hknpBodyId, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> & hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::operator=(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>);
template bool hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::operator!=(hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>) const;
template bool hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>::operator!=(hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>) const;
template hknpDeactivatedIsland *& hkArrayBase<hknpDeactivatedIsland *>::operator[](int);
template hknpBodyManager::ScheduledBodyChange & hkArrayBase<hknpBodyManager::ScheduledBodyChange>::operator[](int);
template hknpBodyManager::ScheduledBodyChange const & hkArrayBase<hknpBodyManager::ScheduledBodyChange>::operator[](int) const;
template hkAabb16 & hkArrayBase<hkAabb16>::operator[](int);
template hknpBodyIdPair & hkArrayBase<hknpBodyIdPair>::operator[](int);
template hknpDeactivationState & hkArrayBase<hknpDeactivationState>::operator[](int);
template hknpMotion & hkArrayBase<hknpMotion>::operator[](int);
template struct EmitConversion<hkRefPtr<hknpBodyQualityLibrary>, hknpBodyQualityLibrary *>;
template hknpBodyManager::ScheduledBodyChange & hkArrayBase<hknpBodyManager::ScheduledBodyChange>::_expandOne(hkMemoryAllocator &);
template void hkSignal2<hknpWorld *, hknpBodyId>::_fire(hknpWorld *, hknpBodyId);
template void hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::_fire(hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &);
template void hkSignal3<hknpWorld *, hknpBodyId, bool>::_fire(hknpWorld *, hknpBodyId, bool);
template void hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const &);
template hkResult hkArrayBase<hknpBodyIdPair>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hknpBodyIdPair>::_setSize(hkMemoryAllocator &, int);
template struct Emit<hknpMotion & (hknpWorld::*)(hknpMotionId), &hknpWorld::accessMotionUnchecked>;
template struct Emit<void (hknpWorld::*)(const hknpApiCommand &), &hknpWorld::addTrace>;
template bool hkFlags<hknpBody::SpuFlagsEnum, unsigned char>::allAreSet(unsigned char) const;
template unsigned int hkFlags<hknpShape::FlagsEnum, unsigned short>::anyIsSet(unsigned short) const;
template unsigned int hkFlags<hknpBody::SpuFlagsEnum, unsigned char>::anyIsSet(unsigned char) const;
template struct Emit<unsigned int (hknpWorld::*)() const, &hknpWorld::areConsistencyChecksEnabled>;
template hknpBody const * hkArrayBase<hknpBody>::begin() const;
template void hkFlags<hknpBody::SpuFlagsEnum, unsigned char>::clear(unsigned char);
template void hkFlags<void, int>::clear(int);
template hknpBodyManager::ScheduledBodyChange & hkArray<hknpBodyManager::ScheduledBodyChange, hkContainerHeapAllocator>::expandOne();
template void hkSignal2<hknpWorld *, hknpBodyId>::fire(hknpWorld *, hknpBodyId);
template void hkSignal3<hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &>::fire(hknpWorld *, hknpBodyId, hkRefPtr<hknpShape const> &);
template void hkSignal3<hknpWorld *, hknpBodyId, bool>::fire(hknpWorld *, hknpBodyId, bool);
template unsigned short hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::get() const;
template unsigned char hkFlags<hknpBody::SpuFlagsEnum, unsigned char>::get() const;
template int hkFlags<void, int>::get() const;
template struct Emit<const hknpBodyQualityLibrary * (hknpWorld::*)() const, &hknpWorld::getBodyQualityLibrary>;
template int hkArrayBase<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hknpBodyManager::ScheduledBodyChange>::getCapacity() const;
template int hkArrayBase<hknpBodyIdPair>::getCapacity() const;
template struct Emit<hkFlags<hknpShape::FlagsEnum, unsigned short> (hknpShape::*)() const, &hknpShape::getFlags>;
template struct Emit<const hknpBody & (hknpWorld::*)(hknpBodyId) const, &hknpWorld::getSimulatedBody>;
template int hkArrayBase<hknpBodyManager::ScheduledBodyChange>::getSize() const;
template int hkArrayBase<hknpBodyIdPair>::getSize() const;
template struct Emit<void (*)(const hkRotationf &, hkVector4f &), &hkQuaternion_setFromRotationFpu>;
template struct Emit<unsigned int (hknpWorld::*)() const, &hknpWorld::isDeactivationEnabled>;
template bool hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::isValid() const;
template void hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum, unsigned short>::orWith(unsigned short);
template void hkFlags<hknpBody::SpuFlagsEnum, unsigned char>::orWith(unsigned char);
template void hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> const &);
template void hkArrayBase<hknpBodyIdPair>::pushBackUnchecked(hknpBodyIdPair const &);
template hkResult hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hknpBodyIdPair, hkContainerHeapAllocator>::setSize(int);
template hknpBodyQualityLibrary * hkRefPtr<hknpBodyQualityLibrary>::val() const;
template unsigned char hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant>::value() const;
template unsigned short hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>::value() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hknpShape::MassConfig(); }
#pragma inline_depth()
