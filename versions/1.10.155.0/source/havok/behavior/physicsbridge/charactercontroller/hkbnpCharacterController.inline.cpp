// The inline functions and templates of headers that the original's compiler wrote out for hkbnpCharacterController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbCharacterController;
class __declspec(dllexport) hkbnpCharacterController;
class __declspec(dllexport) hkbDockingDriver;

#include "havok/behavior/physicsbridge/charactercontroller/hkbnpcharactercontroller.h"
#include "havok/behavior/utilities/physics/interface/hkbcharactercontroller.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/utils/hknpcharactermovementutil.h"
#include "havok/source/behavior/behavior/driver/docking/hkbdockingdriver.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"

template hkEnum<hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace, unsigned char>::hkEnum(hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace);
template hkEnum<hknpCharacterSurfaceInfo::SupportedState, unsigned char>::hkEnum(hknpCharacterSurfaceInfo::SupportedState);
template void hkEnum<hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace, unsigned char>::operator=(hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace);
