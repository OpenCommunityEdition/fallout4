#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x142a5d1d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a5d1e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a5d1e0

// @f4 0x142a5d1f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a5d200 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a5d200
