#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <float.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"
#include <type_traits>
#include "BSFixedString.h"
#include <new>
#include <atomic>
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>
#include "BSPathingLocation.h"
#include <windows.h>
#include <emmintrin.h>

// @f4 0x142abfc20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142abfc30 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142abfc30

// @f4 0x142abfc40
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142abfc50 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142abfc50

// @f4 0x142abfc60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142abfc70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142abfc70

// @f4 0x142abfc80
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142abfc90 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142abfc90

// @f4 0x142abfca0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142abfcb0 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142abfcb0
