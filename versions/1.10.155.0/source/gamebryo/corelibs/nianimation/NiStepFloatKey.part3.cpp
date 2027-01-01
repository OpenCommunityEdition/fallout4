#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <new>

// @f4 0x141c50c70
// NiStepFloatKey::RegisterLoader   nistepfloatkey.cpp:23
namespace f4m_141c50c80 {
typedef void (*Handler)();

extern bool bRegistered;
extern uint8_t DAT_145c0b7e5;
extern Handler DAT_145c0aa88;
extern Handler DAT_145c0aba8;
extern Handler DAT_145c0acc8;
extern Handler DAT_145c0ade8;
extern Handler DAT_145c0af08;
extern Handler DAT_145c0b028;
extern Handler DAT_145c0b148;
extern Handler DAT_145c0b268;
extern Handler DAT_145c0b388;
extern Handler DAT_145c0b4a8;
extern Handler DAT_145c0b5c8;
extern Handler DAT_145c0b6e8;

void NiStepFloatKey_CreateFromStream();
void NiStepFloatKey_SaveToStream();
void NiStepFloatKey_Copy();
void NiStepFloatKey_CreateArray();
void NiStepFloatKey_DeleteArray();
void NiStepFloatKey_Interpolate();
void NiStepFloatKey_Equal();
void NiStepFloatKey_FillDerivedVals();
void NiStepFloatKey_Insert();

// Fills the handler table once; returns 1 on the first call and 0 afterwards.
int NiStepFloatKey_RegisterLoader()
{
    if (bRegistered)
        return 0;
    bRegistered = true;
    DAT_145c0aa88 = NiStepFloatKey_CreateFromStream;
    DAT_145c0b7e5 = 8;
    DAT_145c0b5c8 = NiStepFloatKey_SaveToStream;
    DAT_145c0aba8 = 0;
    DAT_145c0b148 = NiStepFloatKey_Copy;
    DAT_145c0ade8 = 0;
    DAT_145c0b268 = NiStepFloatKey_CreateArray;
    DAT_145c0af08 = 0;
    DAT_145c0b388 = NiStepFloatKey_DeleteArray;
    DAT_145c0acc8 = NiStepFloatKey_Interpolate;
    DAT_145c0b028 = NiStepFloatKey_Equal;
    DAT_145c0b6e8 = NiStepFloatKey_FillDerivedVals;
    DAT_145c0b4a8 = NiStepFloatKey_Insert;
    return 1;
}
}   // namespace f4m_141c50c80

// @f4 0x141c50eb0
// NiStepFloatKey::SaveToStream   nistepfloatkey.cpp:144
namespace f4m_141c50ec0 {
void NiFloatKey_SaveBinary(void* self, void** e);
void ProcessElements_141c50ec0(void* self, void** p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiFloatKey_SaveBinary(self, p + i); }
}   // namespace f4m_141c50ec0

// @f4 0x141c50f10
// NiStepFloatKey::Copy   nistepfloatkey.cpp:63
namespace f4m_141c50f20 {
void NiStepFloatKey_Copy(unsigned* dest, const unsigned* source)
{
    dest[0] = source[0];
    dest[1] = source[1];
}
}   // namespace f4m_141c50f20

// @f4 0x141c511d0
// NiStepFloatKey::Interpolate   nistepfloatkey.cpp:52
namespace f4m_141c511e0 {
struct Entry_141c511e0 { unsigned unknown; unsigned value; };
extern const float DAT_142c48d60;

void NiStepFloatKey_Interpolate(float weight, const Entry_141c511e0* left, const Entry_141c511e0* right, unsigned* result)
{
    if (!(weight >= DAT_142c48d60))
        *result = left->value;
    else
        *result = right->value;
}
}   // namespace f4m_141c511e0

// @f4 0x141c511f0
// NiStepFloatKey::Equal   nistepfloatkey.cpp:46
namespace f4m_141c51200 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiFloatKey_Equal();

void NiStepFloatKey_Equal(void)
{
    NiFloatKey_Equal();
    return;
}
}   // namespace f4m_141c51200

// @f4 0x141c51250
// NiStepFloatKey::`vector deleting destructor'
namespace f4m_141c51260 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepFloatKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c51260

// @f4 0x142af2160
// `dynamic initializer for 'theNiStepFloatKeyautoloader''   nistepfloatkey.cpp:23
namespace f4m_142af2170 {
extern uint32_t NiStepFloatKeyautoloaderresult;
uint32_t NiStepFloatKey_RegisterLoader();

void init_theNiStepFloatKeyautoloader()
{
    NiStepFloatKeyautoloaderresult = NiStepFloatKey_RegisterLoader();
}
}   // namespace f4m_142af2170
