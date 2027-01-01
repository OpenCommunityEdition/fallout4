#include "f4_common.h"
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "BSFixedString.h"
#include <type_traits>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <intrin.h>
#include "Setting.h"
#include "BSExtraData.h"
#include <float.h>
#include "BSTArray.h"
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <functional>
#include <memory>
#include "BSScrapArray.h"
#include <atomic>
#include <xutility>
#include "NiObject.h"
#include <stdarg.h>
#include <stddef.h>
#include <emmintrin.h>
#include <algorithm>
#include <vector>

// @f4 0x14054ffc0
// bhkCharacterController::QShapeType   bhkcharactercontroller.inl:104
namespace f4m_14054ffd0 {
struct FUN_14054ffd0_Object {
    uint8_t base[0x354];
    uint32_t value;
};

// Returns the 32-bit field at offset 0x354.
uint32_t bhkCharacterController_QShapeType(FUN_14054ffd0_Object* object)
{
    return object->value;
}
}   // namespace f4m_14054ffd0
