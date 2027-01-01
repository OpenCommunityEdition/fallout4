#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <type_traits>
#include <atomic>
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x1410ed910
// CombatPathingGoalPolicy::GetGoalLocation   combatpathingpolicy.h:40
namespace f4m_1410ed920 {
// Always false (a trivial override).
bool CombatPathingGoalPolicy_GetGoalLocation()
{
    return false;
}
}   // namespace f4m_1410ed920
