#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <new>

// @f4 0x141c50560
// NiStepColorKey::RegisterLoader   nistepcolorkey.cpp:20
namespace f4m_141c50570 {
extern void (*DAT_145c0ab18)();
extern void* DAT_145c0ac38;
extern void (*DAT_145c0ad58)();
extern void* DAT_145c0ae78;
extern void* DAT_145c0af98;
extern void (*DAT_145c0b0b8)();
extern void (*DAT_145c0b1d8)();
extern void (*DAT_145c0b2f8)();
extern void (*DAT_145c0b418)();
extern void* DAT_145c0b778;
extern void (*DAT_145c0b658)();
extern void (*DAT_145c0b538)();
extern uint8_t DAT_145c0b7f7;
extern bool bRegistered;

void NiStepColorKey_CreateFromStream();
void NiStepColorKey_SaveToStream();
void NiStepColorKey_Interpolate();
void NiStepColorKey_Equal();
void NiStepColorKey_Insert();
void NiStepColorKey_Copy();
void NiStepColorKey_CreateArray();
void NiStepColorKey_DeleteArray();

int NiStepColorKey_RegisterLoader()
{
    if (bRegistered) {
        return 0;
    }
    bRegistered = true;
    DAT_145c0ab18 = NiStepColorKey_CreateFromStream;
    DAT_145c0b7f7 = 20;
    DAT_145c0b658 = NiStepColorKey_SaveToStream;
    DAT_145c0ac38 = 0;
    DAT_145c0b1d8 = NiStepColorKey_Copy;
    DAT_145c0ae78 = 0;
    DAT_145c0b2f8 = NiStepColorKey_CreateArray;
    DAT_145c0af98 = 0;
    DAT_145c0b418 = NiStepColorKey_DeleteArray;
    DAT_145c0b778 = 0;
    DAT_145c0ad58 = NiStepColorKey_Interpolate;
    DAT_145c0b0b8 = NiStepColorKey_Equal;
    DAT_145c0b538 = NiStepColorKey_Insert;
    return 1;
}
}   // namespace f4m_141c50570

// @f4 0x141c50620
// NiStepColorKey::RegisterSupportedFunctions   nistepcolorkey.cpp:25
namespace f4m_141c50630 {
extern void* NiAnimationKey_ms_interps[];
extern char NiStepColorKey_Interpolate[];
extern unsigned __int64 NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern char NiStepColorKey_Equal[];
extern unsigned __int64 NiAnimationKey_ms_interpd1s[];
extern unsigned __int64 NiAnimationKey_ms_interpd2s[];
extern unsigned __int64 NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_inserts[];
void NiStepColorKey_Insert();

void NiStepColorKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepColorKey_Interpolate;
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepColorKey_Equal;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiStepColorKey_Insert;
}
}   // namespace f4m_141c50630

// @f4 0x141c507a0
// NiStepColorKey::SaveToStream   nistepcolorkey.cpp:128
namespace f4m_141c507b0 {
// NiStream, declared as an opaque stream object.
struct NiStream;

// src: PDB 1.10.155
struct NiAnimationKey
{
    float m_fTime;
};

// src: PDB 1.10.155
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155
struct NiColorKey : NiAnimationKey
{
    NiColorA m_Color;
};

// src: PDB 1.10.155
struct NiStepColorKey : NiColorKey
{
    // Saves a run of step colour keys; every key of the run is written one after the other.
    static void SaveToStream(NiStream* stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys);
};

// Saves one colour key (a time plus a colour) to the stream.
void NiColorKey_SaveBinary(NiStream* stream, NiColorKey* pkKey);

void NiStepColorKey::SaveToStream(NiStream* stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys)
{
    if (uiNumKeys != 0)
    {
        __int64 uiRemaining = uiNumKeys;
        do
        {
            NiColorKey_SaveBinary(stream, (NiColorKey*)pkKeys);
            pkKeys += 5;
        } while (--uiRemaining != 0);
    }
}
}   // namespace f4m_141c507b0

// @f4 0x141c50800
// NiStepColorKey::Copy   nistepcolorkey.cpp:37
namespace f4m_141c50810 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiStepColorKey_Copy(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c50810

// @f4 0x141c508f0
// NiStepColorKey::DeleteArray   nistepcolorkey.cpp:51
namespace f4m_141c50900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiStepColorKey_DeleteArray(void* apArg1)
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
}   // namespace f4m_141c50900

// @f4 0x141c50ba0
// NiStepColorKeyautoloader::NiStepColorKeyautoloader   nistepcolorkey.cpp:20
namespace f4m_141c50bb0 {
extern int NiStepColorKeyautoloaderresult;
int NiStepColorKey_RegisterLoader(void*);

void* NiStepColorKeyautoloader_ctor(void* apArg1)
{
    NiStepColorKeyautoloaderresult = NiStepColorKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c50bb0

// @f4 0x141c50bd0
// NiStepColorKey::`vector deleting destructor'
namespace f4m_141c50be0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepColorKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c50be0

// @f4 0x141c50c60
// NiStepColorKey::Equal   nistepcolorkey.inl:28
namespace f4m_141c50c70 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiColorKey_Equal();

void NiStepColorKey_Equal_2(void)
{
    NiColorKey_Equal();
    return;
}
}   // namespace f4m_141c50c70

// @f4 0x142af2140
// `dynamic initializer for 'theNiStepColorKeyautoloader''   nistepcolorkey.cpp:20
namespace f4m_142af2150 {
extern uint32_t NiStepColorKeyautoloaderresult;
uint32_t NiStepColorKey_RegisterLoader();

void init_theNiStepColorKeyautoloader()
{
    NiStepColorKeyautoloaderresult = NiStepColorKey_RegisterLoader();
}
}   // namespace f4m_142af2150
