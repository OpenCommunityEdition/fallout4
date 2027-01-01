// The inline functions and templates of headers that the original's compiler wrote out for bhkConstraint.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkpConstraintListener;
class __declspec(dllexport) hkpConstraintInstance;
class __declspec(dllexport) hkpSpringDamperConstraintMotor;
class __declspec(dllexport) hkpVelocityConstraintMotor;
class __declspec(dllexport) bhkConstraint;
class __declspec(dllexport) bhkEntity;
class __declspec(dllexport) hkConstraintCinfo;
#endif

#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinaryloadsave.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"
#include "havok/source/physics/constraint/motor/springdamper/hkpspringdamperconstraintmotor.h"
#include "havok/source/physics/constraint/motor/velocity/hkpvelocityconstraintmotor.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
// template void NiBinaryStreamLoad<hkpConstraintInstance::ConstraintPriority>(NiBinaryStream &, hkpConstraintInstance::ConstraintPriority *, unsigned int);
template void NiBinaryStreamSave<hkEnum<hkpConstraintMotor::MotorType, signed char>>(NiBinaryStream &, hkEnum<hkpConstraintMotor::MotorType, signed char> const *, unsigned int);
#ifndef BETAVERSION
template void NiBinaryStreamSave<hkpConstraintInstance::ConstraintPriority>(NiBinaryStream &, hkpConstraintInstance::ConstraintPriority const *, unsigned int);
#endif
#ifndef BETAVERSION
template void NiStreamLoadBinary<hkpConstraintInstance::ConstraintPriority>(NiStream &, hkpConstraintInstance::ConstraintPriority &);
#endif
template void NiStreamSaveBinary<hkEnum<hkpConstraintMotor::MotorType, signed char>>(NiStream &, hkEnum<hkpConstraintMotor::MotorType, signed char> const &);
#ifndef BETAVERSION
template void NiStreamSaveBinary<hkpConstraintInstance::ConstraintPriority>(NiStream &, hkpConstraintInstance::ConstraintPriority const &);
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkEnum<hkpConstraintInstance::ConstraintPriority, unsigned char>, hkpConstraintInstance::ConstraintPriority>;
#endif
template struct EmitConversion<hkEnum<hkpConstraintMotor::MotorType, signed char>, hkpConstraintMotor::MotorType>;
template int hkSmallArray<hkpConstraintListener *>::indexOf(hkpConstraintListener *const &) const;
#endif
