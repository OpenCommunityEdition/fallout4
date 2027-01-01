#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <type_traits>

// @f4 0x140798bb0
// PathingRequestStopMoving::PathingRequestStopMoving   pathingrequeststopmoving.cpp:24
namespace f4m_140798bc0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint8_t DAT_13f798bed[];
extern void PathingRequest_ctor(void);

uint64_t * PathingRequestStopMoving_ctor(uint64_t * __restrict self)
{
  PathingRequest_ctor();
  *(uint64_t *)self = (uint64_t)&DAT_13f798bed[0x142d01328u - 0x13f798bed];
  uint8_t *bytes;
  bytes = (uint8_t *)self;
  bytes[0x83] = bytes[0x83] & 0xfe;
  bytes[131] = bytes[0x83] | 2;
  *(uint32_t *)(bytes + 0x8c) = 0x7f7fffff;
  ((uint32_t *)bytes)[0x36] |= 0x200u;
  return self;
}
}   // namespace f4m_140798bc0

// @f4 0x140798c00
// PathingRequestStopMoving::GetType   pathingrequeststopmoving.cpp:33
namespace f4m_140798c10 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestStopMoving_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestStopMoving", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140798c10

// @f4 0x140798c40
// PathingRequestStopMoving::GetClassType   pathingrequeststopmoving.cpp:40
namespace f4m_140798c50 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestStopMoving_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestStopMoving", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140798c50

// @f4 0x140798f80
// PathingRequestStopMoving::`scalar deleting destructor'
namespace f4m_140798f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestStopMoving_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140798f90

// @f4 0x140799090
// BSPathingGoal::SetGoalRadius   bspathinggoal.h:107
namespace f4m_1407990a0 {
extern float DAT_142c48d68;

void BSPathingGoal_SetGoalRadius(uint64_t arg1, float arg2, uint64_t arg3)
{
    *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) & 0xfc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) | static_cast<uint8_t>(arg3));
    if (!(static_cast<uint32_t>(arg3) == 0)) {
        if (!(!(arg2 > _mm_cvtss_f32(_mm_setzero_ps())))) {
            *reinterpret_cast<float*>(arg1 + 0x44) = arg2;
            return;
        }
        const float value3 = DAT_142c48d68;
        *reinterpret_cast<float*>(arg1 + 0x44) = value3;
        return;
    }
    const float value3 = DAT_142c48d68;
    *reinterpret_cast<float*>(arg1 + 0x44) = value3;
    return;
}
}   // namespace f4m_1407990a0

// @f4 0x142a665e0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestStopMoving''   pathingrequeststopmoving.cpp:18
namespace f4m_142a665f0 {
extern int icrc;
extern unsigned char DAT_145a07620[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestStopMoving();

void init_autoRegisterPathingRequestStopMoving()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestStopMoving", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a07620, icrc);
    atexit_f(destroy_autoRegisterPathingRequestStopMoving);
}
}   // namespace f4m_142a665f0

// @f4 0x142bbe5d0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestStopMoving''
namespace f4m_142bbe5e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07620;

void destroy_autoRegisterPathingRequestStopMoving()
{
    DAT_145a07620 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe5e0
