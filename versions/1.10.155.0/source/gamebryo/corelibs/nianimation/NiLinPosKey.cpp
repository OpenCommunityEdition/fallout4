#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141c4efe0
// NiLinPosKey::RegisterLoader   nilinposkey.cpp:20
namespace f4m_141c4eff0 {
// Forward declarations for callee functions // src: PDB 1.10.155
__int64 NiLinPosKey_CreateFromStream(void); // NiLinPosKey::CreateFromStream
__int64 NiLinPosKey_SaveToStream(void); // NiLinPosKey::SaveToStream
__int64 NiLinPosKey_Copy(void); // NiLinPosKey::Copy
__int64 NiLinPosKey_CreateArray(void); // NiLinPosKey::CreateArray
__int64 NiLinPosKey_DeleteArray(void); // NiLinPosKey::DeleteArray
__int64 NiLinPosKey_ComputeMaxCurvature(void); // NiLinPosKey::ComputeMaxCurvature
__int64 NiLinPosKey_Interpolate(void); // NiLinPosKey::Interpolate
__int64 NiLinPosKey_InterpolateD1(void); // NiLinPosKey::InterpolateD1
__int64 NiLinPosKey_InterpolateD2(void); // NiLinPosKey::InterpolateD2
__int64 NiLinPosKey_Equal(void); // NiLinPosKey::Equal
__int64 NiLinPosKey_FillDerivedVals(void); // NiLinPosKey::FillDerivedVals
__int64 NiLinPosKey_Insert(void); // NiLinPosKey::Insert

// Globals from DECLS.txt
extern unsigned __int64 DAT_145c0aa98;
extern unsigned __int64 DAT_145c0abb8;
extern unsigned __int64 DAT_145c0acd8;
extern unsigned __int64 DAT_145c0adf8;
extern unsigned __int64 DAT_145c0af18;
extern unsigned __int64 DAT_145c0b038;
extern unsigned __int64 DAT_145c0b158;
extern unsigned __int64 DAT_145c0b278;
extern unsigned __int64 DAT_145c0b398;
extern unsigned __int64 DAT_145c0b4b8;
extern unsigned __int64 DAT_145c0b5d8;
extern unsigned __int64 DAT_145c0b6f8;
extern unsigned char DAT_145c0b7e7;
extern unsigned char bRegistered;

// NiLinPosKey::RegisterLoader // src: PDB 1.10.155
__int64 NiLinPosKey_RegisterLoader(void)
{
    if (bRegistered)
        return 0;
    bRegistered = 1;
    DAT_145c0b7e7 = 16;
    DAT_145c0aa98 = (__int64)NiLinPosKey_CreateFromStream;
    DAT_145c0b5d8 = (__int64)NiLinPosKey_SaveToStream;
    DAT_145c0b158 = (__int64)NiLinPosKey_Copy;
    DAT_145c0b278 = (__int64)NiLinPosKey_CreateArray;
    DAT_145c0b398 = (__int64)NiLinPosKey_DeleteArray;
    DAT_145c0abb8 = (__int64)NiLinPosKey_ComputeMaxCurvature;
    DAT_145c0acd8 = (__int64)NiLinPosKey_Interpolate;
    DAT_145c0adf8 = (__int64)NiLinPosKey_InterpolateD1;
    DAT_145c0af18 = (__int64)NiLinPosKey_InterpolateD2;
    DAT_145c0b038 = (__int64)NiLinPosKey_Equal;
    DAT_145c0b6f8 = (__int64)NiLinPosKey_FillDerivedVals;
    DAT_145c0b4b8 = (__int64)NiLinPosKey_Insert;
    return 1;
}
}   // namespace f4m_141c4eff0

// @f4 0x141c4f0b0
// NiLinPosKey::RegisterSupportedFunctions   nilinposkey.cpp:25
namespace f4m_141c4f0c0 {
extern void* NiAnimationKey_ms_curves[];
extern char NiLinPosKey_ComputeMaxCurvature_2[];
extern void* NiAnimationKey_ms_interps[];
extern char NiLinPosKey_Interpolate_2[];
extern void* NiAnimationKey_ms_interpd1s[];
extern char NiLinPosKey_InterpolateD1_2[];
extern void* NiAnimationKey_ms_interpd2s[];
extern char NiLinPosKey_InterpolateD2_2[];
extern void* NiAnimationKey_ms_equals[];
extern char NiLinPosKey_Equal_2[];
extern void* NiAnimationKey_ms_fillderived[];
extern char NiLinPosKey_FillDerivedVals_2[];
extern void* NiAnimationKey_ms_inserts[];
void NiLinPosKey_Insert();

void NiLinPosKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_ComputeMaxCurvature_2;
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_Interpolate_2;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_InterpolateD1_2;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_InterpolateD2_2;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_Equal_2;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinPosKey_FillDerivedVals_2;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiLinPosKey_Insert;
}
}   // namespace f4m_141c4f0c0

// @f4 0x141c4f240
// NiLinPosKey::SaveToStream   nilinposkey.cpp:155
namespace f4m_141c4f250 {
struct Element
{
    uint8_t unknown000[0x10];
};

extern "C" void NiPosKey_SaveBinary(void* object, void* element);

void NiLinPosKey_SaveToStream(void* object, Element* elements, uint32_t count)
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
}   // namespace f4m_141c4f250

// @f4 0x141c4f2a0
// NiLinPosKey::Copy   nilinposkey.cpp:43
namespace f4m_141c4f2b0 {
// Same code as 0x141d28110 (matched). Original name unknown.

struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

void NiLinPosKey_Copy(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}
}   // namespace f4m_141c4f2b0

// @f4 0x141c4f360
// NiLinPosKey::DeleteArray   nilinposkey.cpp:57
namespace f4m_141c4f370 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiLinPosKey_DeleteArray(void* apArg1)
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
}   // namespace f4m_141c4f370

// @f4 0x141c4f590
// NiLinPosKey::ComputeMaxCurvature   nilinposkey.cpp:36
namespace f4m_141c4f5a0 {
// Same code as 0x14104dbb0 (matched). Original name unknown.
float NiLinPosKey_ComputeMaxCurvature()
{
    return 0.0f;
}
}   // namespace f4m_141c4f5a0

// @f4 0x141c4f680
// NiLinPosKeyautoloader::NiLinPosKeyautoloader   nilinposkey.cpp:20
namespace f4m_141c4f690 {
extern int NiLinPosKeyautoloaderresult;
int NiLinPosKey_RegisterLoader(void*);

void* NiLinPosKeyautoloader_ctor(void* apArg1)
{
    NiLinPosKeyautoloaderresult = NiLinPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4f690

// @f4 0x141c4f6b0
// NiLinPosKey::`vector deleting destructor'
namespace f4m_141c4f6c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiLinPosKey_vector_deleting_destructor(void* apArg1, unsigned char apArg2)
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
}   // namespace f4m_141c4f6c0

// @f4 0x141c4f740
// NiLinPosKey::Equal   nilinposkey.inl:28
namespace f4m_141c4f750 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPosKey_Equal();

void NiLinPosKey_Equal(void)
{
    NiPosKey_Equal();
    return;
}
}   // namespace f4m_141c4f750

// @f4 0x141c4f750
// NiLinPosKey::FillDerivedVals   nilinposkey.inl:34
namespace f4m_141c4f760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiLinPosKey_FillDerivedVals()
{
}
}   // namespace f4m_141c4f760

// @f4 0x142af2090
// `dynamic initializer for 'theNiLinPosKeyautoloader''   nilinposkey.cpp:20
namespace f4m_142af20a0 {
extern uint32_t NiLinPosKeyautoloaderresult;
uint32_t NiLinPosKey_RegisterLoader();

void init_theNiLinPosKeyautoloader()
{
    NiLinPosKeyautoloaderresult = NiLinPosKey_RegisterLoader();
}
}   // namespace f4m_142af20a0
