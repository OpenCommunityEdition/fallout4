#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141c4ec50
// NiLinFloatKey::SaveToStream   nilinfloatkey.cpp:144
namespace f4m_141c4ec60 {
void NiFloatKey_SaveBinary(void* self, void** e);
void ProcessElements_141c4ec60(void* self, void** p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiFloatKey_SaveBinary(self, p + i); }
}   // namespace f4m_141c4ec60

// @f4 0x141c4ecb0
// NiLinFloatKey::Copy   nilinfloatkey.cpp:63
namespace f4m_141c4ecc0 {
void NiLinFloatKey_Copy(unsigned* dest, const unsigned* source)
{
    dest[0] = source[0];
    dest[1] = source[1];
}
}   // namespace f4m_141c4ecc0

// @f4 0x141c4ed70
// NiLinFloatKey::DeleteArray   nilinfloatkey.cpp:77
namespace f4m_141c4ed80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiLinFloatKey_DeleteArray(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c4ed80

// @f4 0x141c4ef70
// NiLinFloatKey::Interpolate   nilinfloatkey.cpp:52
namespace f4m_141c4ef80 {
float NiInterpScalar_Linear(uint64_t, float, float);

float NiLinFloatKey_Interpolate(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const float value1 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value2 = *reinterpret_cast<const float*>(arg2 + 0x4);
    const float callResult1 = NiInterpScalar_Linear(arg1, value2, value1);
    *reinterpret_cast<float*>(arg4) = callResult1;
    return callResult1;
}
}   // namespace f4m_141c4ef80

// @f4 0x141c4efa0
// NiLinFloatKey::Equal   nilinfloatkey.cpp:46
namespace f4m_141c4efb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiFloatKey_Equal();

void NiLinFloatKey_Equal(void)
{
    NiFloatKey_Equal();
    return;
}
}   // namespace f4m_141c4efb0

// @f4 0x142af2070
// `dynamic initializer for 'theNiLinFloatKeyautoloader''   nilinfloatkey.cpp:23
namespace f4m_142af2080 {
extern uint32_t NiLinFloatKeyautoloaderresult;
uint32_t NiLinFloatKey_RegisterLoader();

void init_theNiLinFloatKeyautoloader()
{
    NiLinFloatKeyautoloaderresult = NiLinFloatKey_RegisterLoader();
}
}   // namespace f4m_142af2080
