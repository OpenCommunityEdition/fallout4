#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <float.h>
#include "BSFixedString.h"
#include <type_traits>

// @f4 0x140ffb530
// CombatArea::GetShapeID   combatarea.cpp:80
namespace f4m_140ffb540 {
// CombatArea_GetShapeID: reads a global word.
// src: reasoned â€” movzx of a DAT_-bound global.
extern "C" unsigned short usCombatAreaShapeIDConst_f;
unsigned short CombatArea_GetShapeID(void* self) { return usCombatAreaShapeIDConst_f; }
}   // namespace f4m_140ffb540
