// The inline functions and templates of headers that the original's compiler wrote out for hkbnpCharacterController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpCharacterSurfaceInfo;
class __declspec(dllexport) hkbCharacterController;
class __declspec(dllexport) hkbnpCharacterController;
class __declspec(dllexport) hkbDockingDriver;

#include <new>
#include <xmmintrin.h>
#include "havok/behavior/physicsbridge/charactercontroller/hkbnpcharactercontroller.h"
#include "havok/behavior/utilities/physics/interface/hkbcharactercontroller.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/physics/physics/extensions/charactercontrol/statemachine/utils/hknpcharactermovementutil.h"
#include "havok/source/behavior/behavior/driver/docking/hkbdockingdriver.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
bool (*phkMath_isFinite)(const float) = &hkMath::isFinite;
template hkEnum<hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace, unsigned char>::hkEnum(hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace);
template hkEnum<hknpCharacterSurfaceInfo::SupportedState, unsigned char>::hkEnum(hknpCharacterSurfaceInfo::SupportedState);
template void hkEnum<hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace, unsigned char>::operator=(hknpCharacterMovementUtil::hknpMovementUtilInput::DesiredVelocitySpace);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hknpCharacterMovementUtil::hknpMovementUtilInput(); }
#pragma inline_depth()
