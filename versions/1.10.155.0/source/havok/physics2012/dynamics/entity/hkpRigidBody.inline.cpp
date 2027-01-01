// The inline functions and templates of headers that the original's compiler wrote out for hkpRigidBody.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpKeyframedRigidMotion;
class __declspec(dllexport) hkpMaxSizeMotion;
class __declspec(dllexport) hkpBoxMotion;
class __declspec(dllexport) hkpCharacterMotion;
class __declspec(dllexport) hkpFixedRigidMotion;
class __declspec(dllexport) hkpRigidBody;
class __declspec(dllexport) hkpSphereMotion;
class __declspec(dllexport) hkpThinBoxMotion;
class __declspec(dllexport) hkpWorld;
class __declspec(dllexport) hkpMotion;
class __declspec(dllexport) hkpCollidable;
class __declspec(dllexport) hkpMaterial;
class __declspec(dllexport) hkpEntity;
class __declspec(dllexport) hkReferencedObject;
class __declspec(dllexport) hkMotionState;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkmatrix3util.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/types/physics/motionstate/hkmotionstate.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"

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

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkCheckDeterminismUtil::checkMt<unsigned int>(int, unsigned int const &);
template void hkCheckDeterminismUtil::checkMt<float>(int, float const &);
template void hkCheckDeterminismUtil::checkMt<hkMatrix3f>(int, hkMatrix3f const &);
template void hkCheckDeterminismUtil::checkMt<hkQuaternionf>(int, hkQuaternionf const &);
template void hkCheckDeterminismUtil::checkMt<hkTransformf>(int, hkTransformf const &);
template void hkCheckDeterminismUtil::checkMt<hkVector4f>(int, hkVector4f const &);

template void hkCheckDeterminismUtil::checkMt<bool>(int, bool const &);
template void hkArrayUtil::constructWithArray<hkSimpleProperty>(hkSimpleProperty *, int, hkSimpleProperty const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSimpleProperty>(hkSimpleProperty *, int, hkTrait::TraitBool<0>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<21>();
template hkVector4f * hkAllocateChunk<hkVector4f>(int, int);





template hkArray<hkSimpleProperty, hkContainerHeapAllocator> & hkArray<hkSimpleProperty, hkContainerHeapAllocator>::operator=(hkArray<hkSimpleProperty, hkContainerHeapAllocator> const &);













template struct EmitConversion<hkRefPtr<hkLocalFrame>, hkLocalFrame *>;
template void hkMatrix3UtilImpl<float>::_getDiagonal(hkMatrix3f const &, hkVector4f &);
template hkResult hkArrayBase<hkSimpleProperty>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkSimpleProperty>::copy(hkSimpleProperty *, hkSimpleProperty const *, int);
template hkArrayBase<hkSimpleProperty> & hkArrayBase<hkSimpleProperty>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkSimpleProperty> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkSimpleProperty>::getCapacity() const;
template int hkArrayBase<hkSimpleProperty>::getSize() const;

template hkLocalFrame * hkRefPtr<hkLocalFrame>::val() const;
