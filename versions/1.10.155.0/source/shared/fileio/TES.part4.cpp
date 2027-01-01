#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include <new>
#include <limits.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSFaceGenAnimationData.h"

// @f4 0x14010d580
// bhkCharacterController::SetMinHurtfulMass   bhkcharactercontroller.h:893
namespace f4m_14010d590 {
extern float bhkCharacterController_fMinHurtfulMass;

void bhkCharacterController_SetMinHurtfulMass(float value)
{
    bhkCharacterController_fMinHurtfulMass = value;
}
}   // namespace f4m_14010d590

// @f4 0x14010d590
// bhkCharacterController::SetMoveLimitMass   bhkcharactercontroller.h:878
namespace f4m_14010d5a0 {
extern float bhkCharacterController_fMoveLimitMass;

void bhkCharacterController_SetMoveLimitMass(float value)
{
    bhkCharacterController_fMoveLimitMass = value;
}
}   // namespace f4m_14010d5a0

// @f4 0x14010d5a0
// bhkCharacterController::SetMultipleStepSpeed   bhkcharactercontroller.inl:46
namespace f4m_14010d5b0 {
extern float bhkCharacterController_fMultipleStepSpeedSquared;

void bhkCharacterController_SetMultipleStepSpeed(float value)
{
    bhkCharacterController_fMultipleStepSpeedSquared = value;
}
}   // namespace f4m_14010d5b0
