#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c4f760
// NiLinRotKey::RegisterLoader   nilinrotkey.cpp:20
namespace f4m_141c4f770 {
extern void (*DAT_145c0aac8)();
extern void* DAT_145c0abe8;
extern void (*DAT_145c0ad08)();
extern void* DAT_145c0ae28;
extern void* DAT_145c0af48;
extern void (*DAT_145c0b068)();
extern void (*DAT_145c0b188)();
extern void (*DAT_145c0b2a8)();
extern void (*DAT_145c0b3c8)();
extern void (*DAT_145c0b4e8)();
extern void (*DAT_145c0b608)();
extern void (*DAT_145c0b728)();
extern uint8_t DAT_145c0b7ed;
extern bool bRegistered;

void NiLinRotKey_CreateFromStream();
void NiLinRotKey_SaveToStream();
void NiLinRotKey_Copy();
void NiLinRotKey_CreateArray();
void NiLinRotKey_DeleteArray();
void NiLinRotKey_Insert();
void NiLinRotKey_Interpolate();
void NiLinRotKey_FillDerivedVals();
void NiLinRotKey_Equal();

uint32_t NiLinRotKey_RegisterLoader()
{
    if (bRegistered) {
        return 0;
    }
    bRegistered = true;
    DAT_145c0aac8 = NiLinRotKey_CreateFromStream;
    DAT_145c0b7ed = 20;
    DAT_145c0b608 = NiLinRotKey_SaveToStream;
    DAT_145c0abe8 = 0;
    DAT_145c0b188 = NiLinRotKey_Copy;
    DAT_145c0ae28 = 0;
    DAT_145c0b2a8 = NiLinRotKey_CreateArray;
    DAT_145c0af48 = 0;
    DAT_145c0b3c8 = NiLinRotKey_DeleteArray;
    DAT_145c0ad08 = NiLinRotKey_Interpolate;
    DAT_145c0b068 = NiLinRotKey_Equal;
    DAT_145c0b728 = NiLinRotKey_FillDerivedVals;
    DAT_145c0b4e8 = NiLinRotKey_Insert;
    return 1;
}
}   // namespace f4m_141c4f770

// @f4 0x141c4f820
// NiLinRotKey::RegisterSupportedFunctions   nilinrotkey.cpp:25
namespace f4m_141c4f830 {
extern "C" {
void NiLinRotKey_Interpolate(void);
void NiLinRotKey_Equal(void);
void NiLinRotKey_FillDerivedVals(void);
void NiLinRotKey_Insert(void);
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
void RegisterHandlerSlot_141c4f830(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    NiAnimationKey_ms_interps[idx] = (void*)&NiLinRotKey_Interpolate;
    NiAnimationKey_ms_curves[idx] = 0;
    NiAnimationKey_ms_equals[idx] = (void*)&NiLinRotKey_Equal;
    NiAnimationKey_ms_interpd1s[idx] = 0;
    NiAnimationKey_ms_fillderived[idx] = (void*)&NiLinRotKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[idx] = 0;
    NiAnimationKey_ms_inserts[idx] = (void*)&NiLinRotKey_Insert;
}
}   // namespace f4m_141c4f830

// @f4 0x141c4f9b0
// NiLinRotKey::SaveToStream   nilinrotkey.cpp:133
namespace f4m_141c4f9c0 {
struct Element20_141c4f9c0 { uint32_t v[5]; };
void NiRotKey_SaveBinary(void* self, Element20_141c4f9c0* e);
void ProcessElements_141c4f9c0(void* self, Element20_141c4f9c0* p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiRotKey_SaveBinary(self, p + i); }
}   // namespace f4m_141c4f9c0

// @f4 0x141c4fa10
// NiLinRotKey::Copy   nilinrotkey.cpp:43
namespace f4m_141c4fa20 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiLinRotKey_Copy(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c4fa20

// @f4 0x141c4fb10
// NiLinRotKey::DeleteArray   nilinrotkey.cpp:57
namespace f4m_141c4fb20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiLinRotKey_DeleteArray(void* apArg1)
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
}   // namespace f4m_141c4fb20

// @f4 0x141c4fdb0
// NiLinRotKey::Interpolate   nilinrotkey.cpp:64
namespace f4m_141c4fdc0 {
class NiQuaternion { public: float w,x,y,z; void Slerp(float, const NiQuaternion&, const NiQuaternion&); };
struct RotationKey { float time; NiQuaternion value; };

void NiLinRotKey_Interpolate(float weight, const RotationKey* left, const RotationKey* right, NiQuaternion* result)
{
    result->Slerp(weight, left->value, right->value);
}
}   // namespace f4m_141c4fdc0

// @f4 0x141c4fdd0
// NiLinRotKey::FillDerivedVals   nilinrotkey.cpp:37
namespace f4m_141c4fde0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotKey_FillDerivedVals();

void NiLinRotKey_FillDerivedVals(void)
{
    NiRotKey_FillDerivedVals();
    return;
}
}   // namespace f4m_141c4fde0

// @f4 0x141c4fde0
// NiLinRotKey::NiLinRotKey   nilinrotkey.inl:17
namespace f4m_141c4fdf0 {
void NiQuaternion_ctor(float* object, float first, float second, float third, float fourth);

struct Object
{
    float unknown000;
    float unknown004;
};

Object* NiLinRotKey_ctor(Object* object)
{
    object->unknown000 = -1.0f;
    NiQuaternion_ctor(&object->unknown004, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace f4m_141c4fdf0

// @f4 0x141c4fe10
// NiLinRotKeyautoloader::NiLinRotKeyautoloader   nilinrotkey.cpp:20
namespace f4m_141c4fe20 {
extern int NiLinRotKeyautoloaderresult;
int NiLinRotKey_RegisterLoader(void*);

void* NiLinRotKeyautoloader_ctor(void* apArg1)
{
    NiLinRotKeyautoloaderresult = NiLinRotKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4fe20

// @f4 0x141c4fe40
// NiLinRotKey::`vector deleting destructor'
namespace f4m_141c4fe50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiLinRotKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c4fe50

// @f4 0x141c4fed0
// NiLinRotKey::Equal   nilinrotkey.inl:35
namespace f4m_141c4fee0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotKey_Equal();

void NiLinRotKey_Equal(void)
{
    NiRotKey_Equal();
    return;
}
}   // namespace f4m_141c4fee0

// @f4 0x142af2100
// `dynamic initializer for 'theNiLinRotKeyautoloader''   nilinrotkey.cpp:20
namespace f4m_142af2110 {
extern uint32_t NiLinRotKeyautoloaderresult;
uint32_t NiLinRotKey_RegisterLoader();

void init_theNiLinRotKeyautoloader()
{
    NiLinRotKeyautoloaderresult = NiLinRotKey_RegisterLoader();
}
}   // namespace f4m_142af2110
