#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c512e0
// NiStepPosKey::RegisterLoader   nistepposkey.cpp:20
namespace f4m_141c512f0 {
typedef void (*HandlerFunction)();

extern bool bRegistered;
extern uint8_t DAT_145c0b7eb;
extern HandlerFunction DAT_145c0aab8;
extern HandlerFunction DAT_145c0b5f8;
extern HandlerFunction DAT_145c0b178;
extern HandlerFunction DAT_145c0b298;
extern HandlerFunction DAT_145c0b3b8;
extern HandlerFunction DAT_145c0abd8;
extern HandlerFunction DAT_145c0acf8;
extern HandlerFunction DAT_145c0ae18;
extern HandlerFunction DAT_145c0af38;
extern HandlerFunction DAT_145c0b058;
extern HandlerFunction DAT_145c0b718;
extern HandlerFunction DAT_145c0b4d8;

void NiStepPosKey_CreateFromStream();
void NiStepPosKey_SaveToStream();
void NiStepPosKey_Copy();
void NiStepPosKey_CreateArray();
void NiStepPosKey_DeleteArray();
void NiStepPosKey_ComputeMaxCurvature();
void NiStepPosKey_Interpolate();
void NiStepPosKey_InterpolateD1();
void NiStepPosKey_InterpolateD2();
void NiStepPosKey_Equal();
void NiStepPosKey_FillDerivedVals();
void NiStepPosKey_Insert();

// Installs this module's handlers into the dispatch table once; returns 0 when already installed.
int NiStepPosKey_RegisterLoader()
{
    if (bRegistered)
        return 0;
    bRegistered = true;
    DAT_145c0b7eb = 0x10;
    DAT_145c0aab8 = NiStepPosKey_CreateFromStream;
    DAT_145c0b5f8 = NiStepPosKey_SaveToStream;
    DAT_145c0b178 = NiStepPosKey_Copy;
    DAT_145c0b298 = NiStepPosKey_CreateArray;
    DAT_145c0b3b8 = NiStepPosKey_DeleteArray;
    DAT_145c0abd8 = NiStepPosKey_ComputeMaxCurvature;
    DAT_145c0acf8 = NiStepPosKey_Interpolate;
    DAT_145c0ae18 = NiStepPosKey_InterpolateD1;
    DAT_145c0af38 = NiStepPosKey_InterpolateD2;
    DAT_145c0b058 = NiStepPosKey_Equal;
    DAT_145c0b718 = NiStepPosKey_FillDerivedVals;
    DAT_145c0b4d8 = NiStepPosKey_Insert;
    return 1;
}
}   // namespace f4m_141c512f0

// @f4 0x141c513b0
// NiStepPosKey::RegisterSupportedFunctions   nistepposkey.cpp:25
namespace f4m_141c513c0 {
extern void* NiAnimationKey_ms_curves[];
extern char NiStepPosKey_ComputeMaxCurvature[];
extern void* NiAnimationKey_ms_interps[];
extern char NiStepPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern char NiStepPosKey_InterpolateD1[];
extern void* NiAnimationKey_ms_interpd2s[];
extern char NiStepPosKey_InterpolateD2[];
extern void* NiAnimationKey_ms_equals[];
extern char NiStepPosKey_Equal[];
extern void* NiAnimationKey_ms_fillderived[];
extern char NiStepPosKey_FillDerivedVals[];
extern void* NiAnimationKey_ms_inserts[];
void NiStepPosKey_Insert();

void NiStepPosKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_ComputeMaxCurvature;
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_Equal;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepPosKey_FillDerivedVals;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiStepPosKey_Insert;
}
}   // namespace f4m_141c513c0

// @f4 0x141c51540
// NiStepPosKey::SaveToStream   nistepposkey.cpp:155
namespace f4m_141c51550 {
struct Element
{
    uint8_t unknown000[0x10];
};

extern "C" void NiPosKey_SaveBinary(void* object, void* element);

void NiStepPosKey_SaveToStream(void* object, Element* elements, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Element* current = elements;

    do
    {
        NiPosKey_SaveBinary(object, current);
        ++current;
    } while (--remaining);
}
}   // namespace f4m_141c51550

// @f4 0x141c515a0
// NiStepPosKey::Copy   nistepposkey.cpp:43
namespace f4m_141c515b0 {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void NiStepPosKey_Copy_2(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141c515b0

// @f4 0x141c51660
// NiStepPosKey::DeleteArray   nistepposkey.cpp:57
namespace f4m_141c51670 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiStepPosKey_DeleteArray(void* apArg1)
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
}   // namespace f4m_141c51670

// @f4 0x141c51890
// NiStepPosKey::ComputeMaxCurvature   nistepposkey.cpp:36
namespace f4m_141c518a0 {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float NiStepPosKey_ComputeMaxCurvature_2()
{
    return 0.0f;
}
}   // namespace f4m_141c518a0

// @f4 0x141c51960
// NiStepPosKeyautoloader::NiStepPosKeyautoloader   nistepposkey.cpp:20
namespace f4m_141c51970 {
extern int NiStepPosKeyautoloaderresult;
int NiStepPosKey_RegisterLoader(void*);

void* NiStepPosKeyautoloader_ctor(void* apArg1)
{
    NiStepPosKeyautoloaderresult = NiStepPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c51970

// @f4 0x141c51990
// NiStepPosKey::`vector deleting destructor'
namespace f4m_141c519a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepPosKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c519a0

// @f4 0x141c51a20
// NiStepPosKey::Equal   nistepposkey.inl:28
namespace f4m_141c51a30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPosKey_Equal();

void NiStepPosKey_Equal_2(void)
{
    NiPosKey_Equal();
    return;
}
}   // namespace f4m_141c51a30

// @f4 0x141c51a30
// NiStepPosKey::FillDerivedVals   nistepposkey.inl:34
namespace f4m_141c51a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiStepPosKey_FillDerivedVals_2()
{
}
}   // namespace f4m_141c51a40

// @f4 0x142af2180
// `dynamic initializer for 'theNiStepPosKeyautoloader''   nistepposkey.cpp:20
namespace f4m_142af2190 {
extern uint32_t NiStepPosKeyautoloaderresult;
uint32_t NiStepPosKey_RegisterLoader();

void init_theNiStepPosKeyautoloader()
{
    NiStepPosKeyautoloaderresult = NiStepPosKey_RegisterLoader();
}
}   // namespace f4m_142af2190
