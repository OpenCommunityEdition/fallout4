#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "NiPoint4.h"
#include <stdint.h>
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1429af780
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429af790 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429af790

// @f4 0x1429af7c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429af7d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429af7d0

// @f4 0x1429af7e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429af7f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429af7f0
