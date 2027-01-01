#include "f4_common.h"
#include <type_traits>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "Setting.h"
#include <atomic>

// @f4 0x140c8a230
// bhkCharacterController::GetMinHurtfulMass   bhkcharactercontroller.h:892
namespace f4m_140c8a240 {
extern float bhkCharacterController_fMinHurtfulMass;

float bhkCharacterController_GetMinHurtfulMass()
{
    return bhkCharacterController_fMinHurtfulMass;
}
}   // namespace f4m_140c8a240
