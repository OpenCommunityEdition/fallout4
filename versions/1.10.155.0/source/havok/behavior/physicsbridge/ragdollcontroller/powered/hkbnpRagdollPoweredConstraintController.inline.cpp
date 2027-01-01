// The inline functions and templates of headers that the original's compiler wrote out for hkbnpRagdollPoweredConstraintController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpRagdollMotorController;
class __declspec(dllexport) hkbRagdollController;
class __declspec(dllexport) hkbnpRagdollPoweredConstraintController;
class __declspec(dllexport) hknpRagdollController;
class __declspec(dllexport) hknpWorld;

#include "havok/animation/physicsbridge/ragdoll/controller/hknpragdollcontroller.h"
#include "havok/animation/physicsbridge/ragdoll/controller/motor/hknpragdollmotorcontroller.h"
#include "havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpragdollpoweredconstraintcontroller.h"
#include "havok/behavior/utilities/physics/interface/hkbragdollcontroller.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/constraint/motor/hkpconstraintmotor.h"
#include "havok/physics/physics/dynamics/body/hknpbodyqualitylibrary.h"
#include "havok/physics/physics/dynamics/world/commands/hknpinternalcommands.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"
#include "havok/source/physics/physics/collide/shape/tagcodec/hknpshapetagcodec.h"
#include "havok/source/physics/physics/dynamics/material/hknpmateriallibrary.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertieslibrary.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintid.h"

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

template struct EmitConversion<hkEnum<hkpConstraintMotor::MotorType, signed char>, hkpConstraintMotor::MotorType>;
template void hkArrayBase<float>::_setData(float *, int, int, hkTrait::TraitBool<1>);
template void hkArrayBase<float>::setDataAutoFree(float *, int, int);
template void hkArrayBase<hkQsTransformf>::setDataAutoFree(hkQsTransformf *, int, int);
template void hkArrayBase<float>::setDataUserFree(float *, int, int);

template struct Emit<bool (hknpWorld::*)(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const, &hknpWorld::isConstraintEnabled>;
template struct Emit<bool (hknpWorld::*)(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const, &hknpWorld::isConstraintValid>;
