#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141c4ea10
// NiLinFloatKey::RegisterLoader   nilinfloatkey.cpp:23
namespace f4m_141c4ea20 {
extern void (*DAT_145c0aa68)();
extern void* DAT_145c0ab88;
extern void (*DAT_145c0aca8)();
extern void* DAT_145c0adc8;
extern void* DAT_145c0aee8;
extern void (*DAT_145c0b008)();
extern void (*DAT_145c0b128)();
extern void (*DAT_145c0b248)();
extern void (*DAT_145c0b368)();
extern void (*DAT_145c0b488)();
extern void (*DAT_145c0b5a8)();
extern void (*DAT_145c0b6c8)();
extern uint8_t DAT_145c0b7e1;
extern bool bRegistered;

void NiLinFloatKey_CreateFromStream();
void NiLinFloatKey_SaveToStream();
void NiLinFloatKey_Copy();
void NiLinFloatKey_CreateArray();
void NiLinFloatKey_DeleteArray();
void NiLinFloatKey_Insert();
void NiLinFloatKey_Interpolate();
void NiLinFloatKey_Equal();
void NiLinFloatKey_FillDerivedVals();

uint32_t NiLinFloatKey_RegisterLoader()
{
    if (bRegistered) {
        return 0;
    }
    bRegistered = true;
    DAT_145c0aa68 = NiLinFloatKey_CreateFromStream;
    DAT_145c0b7e1 = 8;
    DAT_145c0b5a8 = NiLinFloatKey_SaveToStream;
    DAT_145c0ab88 = 0;
    DAT_145c0b128 = NiLinFloatKey_Copy;
    DAT_145c0adc8 = 0;
    DAT_145c0b248 = NiLinFloatKey_CreateArray;
    DAT_145c0aee8 = 0;
    DAT_145c0b368 = NiLinFloatKey_DeleteArray;
    DAT_145c0aca8 = NiLinFloatKey_Interpolate;
    DAT_145c0b008 = NiLinFloatKey_Equal;
    DAT_145c0b6c8 = NiLinFloatKey_FillDerivedVals;
    DAT_145c0b488 = NiLinFloatKey_Insert;
    return 1;
}
}   // namespace f4m_141c4ea20

// @f4 0x141c4ead0
// NiLinFloatKey::RegisterSupportedFunctions   nilinfloatkey.cpp:28
namespace f4m_141c4eae0 {
extern "C" {
void NiLinFloatKey_Interpolate(void);
void NiLinFloatKey_Equal(void);
void NiLinFloatKey_FillDerivedVals(void);
void NiLinFloatKey_Insert(void);
extern void* NiAnimationKey_ms_interps[];
extern void* NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_interpd1s[];
extern void* NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_interpd2s[];
extern void* NiAnimationKey_ms_inserts[];
}

// Registers handler slot callbacks in global dispatch tables.
// src: reasoned name
void RegisterHandlerSlot_141c4eae0(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    NiAnimationKey_ms_interps[idx] = (void*)&NiLinFloatKey_Interpolate;
    NiAnimationKey_ms_curves[idx] = 0;
    NiAnimationKey_ms_equals[idx] = (void*)&NiLinFloatKey_Equal;
    NiAnimationKey_ms_interpd1s[idx] = 0;
    NiAnimationKey_ms_fillderived[idx] = (void*)&NiLinFloatKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[idx] = 0;
    NiAnimationKey_ms_inserts[idx] = (void*)&NiLinFloatKey_Insert;
}
}   // namespace f4m_141c4eae0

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

// @f4 0x141c4efb0
// NiLinFloatKey::FillDerivedVals   nilinfloatkey.cpp:40
namespace f4m_141c4efc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiLinFloatKey_FillDerivedVals()
{
}
}   // namespace f4m_141c4efc0

// @f4 0x141c4efc0
// NiLinFloatKeyautoloader::NiLinFloatKeyautoloader   nilinfloatkey.cpp:23
namespace f4m_141c4efd0 {
extern int NiLinFloatKeyautoloaderresult;
int NiLinFloatKey_RegisterLoader(void*);

void* NiLinFloatKeyautoloader_ctor(void* apArg1)
{
    NiLinFloatKeyautoloaderresult = NiLinFloatKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4efd0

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
