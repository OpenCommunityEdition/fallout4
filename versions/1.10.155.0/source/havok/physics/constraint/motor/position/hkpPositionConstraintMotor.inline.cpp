// The inline functions and templates of headers that the original's compiler wrote out for hkpPositionConstraintMotor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpPositionConstraintMotor;
#ifdef BETAVERSION
class __declspec(dllexport) hkReferencedObject;
class __declspec(dllexport) hkpConstraintMotor;
class __declspec(dllexport) hkpLimitedForceConstraintMotor;
#endif

#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/motor/hkpconstraintmotor.h"
#include "havok/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"
#include "havok/physics/constraint/motor/position/hkppositionconstraintmotor.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/constraint/motor/hkpconstraintmotor.h"
#include "havok/source/physics/constraint/motor/position/hkppositionconstraintmotor.h"
#ifdef BETAVERSION
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/physics/constraint/motor/limitedforce/hkplimitedforceconstraintmotor.h"
#endif

template hkEnum<hkpConstraintMotor::MotorType, signed char>::hkEnum(hkpConstraintMotor::MotorType);
template void hkEnum<hkpConstraintMotor::MotorType, signed char>::operator=(hkpConstraintMotor::MotorType);
