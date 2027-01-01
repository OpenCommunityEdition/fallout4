#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c4fee0
// NiStepBoolKey::RegisterLoader   nistepboolkey.cpp:23
namespace f4m_141c4fef0 {
extern void (*DAT_145c0ab78)();
extern void* DAT_145c0ac98;
extern void (*DAT_145c0adb8)();
extern void* DAT_145c0aed8;
extern void* DAT_145c0aff8;
extern void (*DAT_145c0b118)();
extern void (*DAT_145c0b238)();
extern void (*DAT_145c0b358)();
extern void (*DAT_145c0b478)();
extern void (*DAT_145c0b598)();
extern void (*DAT_145c0b6b8)();
extern void (*DAT_145c0b7d8)();
extern uint8_t DAT_145c0b803;
extern bool bRegistered;

void NiStepBoolKey_CreateFromStream();
void NiStepBoolKey_SaveToStream();
void NiStepBoolKey_Copy();
void NiStepBoolKey_CreateArray();
void NiStepBoolKey_DeleteArray();
void NiStepBoolKey_Insert();
void NiStepBoolKey_Interpolate();
void NiStepBoolKey_Equal();
void NiStepBoolKey_FillDerivedVals();

uint32_t NiStepBoolKey_RegisterLoader()
{
    if (bRegistered) {
        return 0;
    }
    bRegistered = true;
    DAT_145c0ab78 = NiStepBoolKey_CreateFromStream;
    DAT_145c0b803 = 8;
    DAT_145c0b6b8 = NiStepBoolKey_SaveToStream;
    DAT_145c0ac98 = 0;
    DAT_145c0b238 = NiStepBoolKey_Copy;
    DAT_145c0aed8 = 0;
    DAT_145c0b358 = NiStepBoolKey_CreateArray;
    DAT_145c0aff8 = 0;
    DAT_145c0b478 = NiStepBoolKey_DeleteArray;
    DAT_145c0adb8 = NiStepBoolKey_Interpolate;
    DAT_145c0b118 = NiStepBoolKey_Equal;
    DAT_145c0b7d8 = NiStepBoolKey_FillDerivedVals;
    DAT_145c0b598 = NiStepBoolKey_Insert;
    return 1;
}
}   // namespace f4m_141c4fef0

// @f4 0x141c4ffa0
// NiStepBoolKey::RegisterSupportedFunctions   nistepboolkey.cpp:28
namespace f4m_141c4ffb0 {
extern "C" {
void NiStepBoolKey_Interpolate_2(void);
void NiStepBoolKey_Equal(void);
void NiStepBoolKey_FillDerivedVals(void);
void NiStepBoolKey_Insert(void);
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
void RegisterHandlerSlot_141c4ffb0(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    NiAnimationKey_ms_interps[idx] = (void*)&NiStepBoolKey_Interpolate_2;
    NiAnimationKey_ms_curves[idx] = 0;
    NiAnimationKey_ms_equals[idx] = (void*)&NiStepBoolKey_Equal;
    NiAnimationKey_ms_interpd1s[idx] = 0;
    NiAnimationKey_ms_fillderived[idx] = (void*)&NiStepBoolKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[idx] = 0;
    NiAnimationKey_ms_inserts[idx] = (void*)&NiStepBoolKey_Insert;
}
}   // namespace f4m_141c4ffb0

// @f4 0x141c50120
// NiStepBoolKey::SaveToStream   nistepboolkey.cpp:132
namespace f4m_141c50130 {
void NiBoolKey_SaveBinary(void* self, void** e);
void ProcessElements_141c50130(void* self, void** p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiBoolKey_SaveBinary(self, p + i); }
}   // namespace f4m_141c50130

// @f4 0x141c50180
// NiStepBoolKey::Copy   nistepboolkey.cpp:51
namespace f4m_141c50190 {
struct Record_141c50190 { unsigned id; unsigned char flag; };

void NiStepBoolKey_Copy(Record_141c50190* dest, const Record_141c50190* source)
{
    dest->id = source->id;
    dest->flag = source->flag;
}
}   // namespace f4m_141c50190

// @f4 0x141c50240
// NiStepBoolKey::DeleteArray   nistepboolkey.cpp:65
namespace f4m_141c50250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiStepBoolKey_DeleteArray(void* apArg1)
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
}   // namespace f4m_141c50250

// @f4 0x141c50440
// NiStepBoolKey::Interpolate   nistepboolkey.cpp:40
namespace f4m_141c50450 {
struct Entry_141c50450 { unsigned unknown; unsigned char value; };
extern const float DAT_142c48d60;

void NiStepBoolKey_Interpolate_2(float weight, const Entry_141c50450* left, const Entry_141c50450* right, unsigned char* result)
{
    if (!(weight >= DAT_142c48d60))
        *result = left->value;
    else
        *result = right->value;
}
}   // namespace f4m_141c50450

// @f4 0x141c50480
// NiStepBoolKeyautoloader::NiStepBoolKeyautoloader   nistepboolkey.cpp:23
namespace f4m_141c50490 {
extern int NiStepBoolKeyautoloaderresult;
int NiStepBoolKey_RegisterLoader(void*);

void* NiStepBoolKeyautoloader_ctor(void* apArg1)
{
    NiStepBoolKeyautoloaderresult = NiStepBoolKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c50490

// @f4 0x141c504b0
// NiStepBoolKey::`vector deleting destructor'
namespace f4m_141c504c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepBoolKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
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
}   // namespace f4m_141c504c0

// @f4 0x141c50540
// NiStepBoolKey::Equal   nistepboolkey.inl:28
namespace f4m_141c50550 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolKey_Equal();

void NiStepBoolKey_Equal(void)
{
    NiBoolKey_Equal();
    return;
}
}   // namespace f4m_141c50550

// @f4 0x141c50550
// NiStepBoolKey::FillDerivedVals   nistepboolkey.inl:34
namespace f4m_141c50560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiStepBoolKey_FillDerivedVals()
{
}
}   // namespace f4m_141c50560

// @f4 0x142af2120
// `dynamic initializer for 'theNiStepBoolKeyautoloader''   nistepboolkey.cpp:23
namespace f4m_142af2130 {
extern uint32_t NiStepBoolKeyautoloaderresult;
uint32_t NiStepBoolKey_RegisterLoader();

void init_theNiStepBoolKeyautoloader()
{
    NiStepBoolKeyautoloaderresult = NiStepBoolKey_RegisterLoader();
}
}   // namespace f4m_142af2130
