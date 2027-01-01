#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <new>

// @f4 0x141c51a40
// NiStepRotKey::RegisterLoader   nisteprotkey.cpp:20
namespace f4m_141c51a50 {
extern void (*DAT_145c0aae8)();
extern void* DAT_145c0ac08;
extern void (*DAT_145c0ad28)();
extern void* DAT_145c0ae48;
extern void* DAT_145c0af68;
extern void (*DAT_145c0b088)();
extern void (*DAT_145c0b1a8)();
extern void (*DAT_145c0b2c8)();
extern void (*DAT_145c0b3e8)();
extern void (*DAT_145c0b508)();
extern void (*DAT_145c0b628)();
extern void (*DAT_145c0b748)();
extern uint8_t DAT_145c0b7f1;
extern bool bRegistered;

void NiStepRotKey_CreateFromStream();
void NiStepRotKey_SaveToStream();
void NiStepRotKey_Copy();
void NiStepRotKey_CreateArray();
void NiStepRotKey_DeleteArray();
void NiStepRotKey_Insert();
void NiStepRotKey_Interpolate();
void NiStepRotKey_FillDerivedVals();
void NiStepRotKey_Equal();

uint32_t NiStepRotKey_RegisterLoader()
{
    if (bRegistered) {
        return 0;
    }
    bRegistered = true;
    DAT_145c0aae8 = NiStepRotKey_CreateFromStream;
    DAT_145c0b7f1 = 20;
    DAT_145c0b628 = NiStepRotKey_SaveToStream;
    DAT_145c0ac08 = 0;
    DAT_145c0b1a8 = NiStepRotKey_Copy;
    DAT_145c0ae48 = 0;
    DAT_145c0b2c8 = NiStepRotKey_CreateArray;
    DAT_145c0af68 = 0;
    DAT_145c0b3e8 = NiStepRotKey_DeleteArray;
    DAT_145c0ad28 = NiStepRotKey_Interpolate;
    DAT_145c0b088 = NiStepRotKey_Equal;
    DAT_145c0b748 = NiStepRotKey_FillDerivedVals;
    DAT_145c0b508 = NiStepRotKey_Insert;
    return 1;
}
}   // namespace f4m_141c51a50

// @f4 0x141c51b00
// NiStepRotKey::RegisterSupportedFunctions   nisteprotkey.cpp:25
namespace f4m_141c51b10 {
// Fills one cell of the dispatch tables (indexed by two kinds, six columns per row): three handlers are set and
// three slots are cleared.
typedef void (*Handler)();

void NiStepRotKey_Interpolate();
void NiStepRotKey_Equal();
void NiStepRotKey_FillDerivedVals();
void NiStepRotKey_Insert();

extern Handler NiAnimationKey_ms_interps[][6];
extern Handler NiAnimationKey_ms_curves[][6];
extern Handler NiAnimationKey_ms_equals[][6];
extern Handler NiAnimationKey_ms_interpd1s[][6];
extern Handler NiAnimationKey_ms_fillderived[][6];
extern Handler NiAnimationKey_ms_interpd2s[][6];
extern Handler NiAnimationKey_ms_inserts[][6];

void NiStepRotKey_RegisterSupportedFunctions(int a_row, int a_column)
{
	NiAnimationKey_ms_interps[a_row][a_column] = NiStepRotKey_Interpolate;
	NiAnimationKey_ms_curves[a_row][a_column] = 0;
	NiAnimationKey_ms_equals[a_row][a_column] = NiStepRotKey_Equal;
	NiAnimationKey_ms_interpd1s[a_row][a_column] = 0;
	NiAnimationKey_ms_fillderived[a_row][a_column] = NiStepRotKey_FillDerivedVals;
	NiAnimationKey_ms_interpd2s[a_row][a_column] = 0;
	NiAnimationKey_ms_inserts[a_row][a_column] = NiStepRotKey_Insert;
}
}   // namespace f4m_141c51b10

// @f4 0x141c51c90
// NiStepRotKey::SaveToStream   nisteprotkey.cpp:135
namespace f4m_141c51ca0 {
struct Element20_141c51ca0 { uint32_t v[5]; };
void NiRotKey_SaveBinary(void* self, Element20_141c51ca0* e);
void ProcessElements_141c51ca0(void* self, Element20_141c51ca0* p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiRotKey_SaveBinary(self, p + i); }
}   // namespace f4m_141c51ca0

// @f4 0x141c51cf0
// NiStepRotKey::Copy   nisteprotkey.cpp:43
namespace f4m_141c51d00 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiStepRotKey_Copy(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c51d00

// @f4 0x141c51df0
// NiStepRotKey::DeleteArray   nisteprotkey.cpp:57
namespace f4m_141c51e00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiStepRotKey_DeleteArray(void* apArg1)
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
}   // namespace f4m_141c51e00

// @f4 0x141c520e0
// NiStepRotKey::FillDerivedVals   nisteprotkey.cpp:37
namespace f4m_141c520f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotKey_FillDerivedVals();

void NiStepRotKey_FillDerivedVals(void)
{
    NiRotKey_FillDerivedVals();
    return;
}
}   // namespace f4m_141c520f0

// @f4 0x141c520f0
// NiStepRotKey::NiStepRotKey   nisteprotkey.inl:17
namespace f4m_141c52100 {
// NiStepRotKey_ctor: resets a keyed value: time -1 and all four components zero. Returns it.

struct Float4Value
{
    void NiQuaternion_ctor(float a_x, float a_y, float a_z, float a_w);

    float x;
    float y;
    float z;
    float w;
};

struct TimedFloat4
{
    TimedFloat4* NiStepRotKey_ctor();

    float time;
    Float4Value value;
};

TimedFloat4* TimedFloat4::NiStepRotKey_ctor()
{
    time = -1.0f;
    value.NiQuaternion_ctor(0.0f, 0.0f, 0.0f, 0.0f);
    return this;
}
}   // namespace f4m_141c52100

// @f4 0x141c52120
// NiStepRotKeyautoloader::NiStepRotKeyautoloader   nisteprotkey.cpp:20
namespace f4m_141c52130 {
extern int NiStepRotKeyautoloaderresult;
int NiStepRotKey_RegisterLoader(void*);

void* NiStepRotKeyautoloader_ctor(void* apArg1)
{
    NiStepRotKeyautoloaderresult = NiStepRotKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c52130

// @f4 0x141c52150
// NiStepRotKey::`vector deleting destructor'
namespace f4m_141c52160 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepRotKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c52160

// @f4 0x141c521e0
// NiStepRotKey::Equal   nisteprotkey.inl:35
namespace f4m_141c521f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotKey_Equal();

void NiStepRotKey_Equal(void)
{
    NiRotKey_Equal();
    return;
}
}   // namespace f4m_141c521f0

// @f4 0x142af21f0
// `dynamic initializer for 'theNiStepRotKeyautoloader''   nisteprotkey.cpp:20
namespace f4m_142af2200 {
extern uint32_t NiStepRotKeyautoloaderresult;
uint32_t NiStepRotKey_RegisterLoader();

void init_theNiStepRotKeyautoloader()
{
    NiStepRotKeyautoloaderresult = NiStepRotKey_RegisterLoader();
}
}   // namespace f4m_142af2200
