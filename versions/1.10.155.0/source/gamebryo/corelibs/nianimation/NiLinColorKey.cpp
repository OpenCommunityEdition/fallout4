#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141c4e340
// NiLinColorKey::RegisterLoader   nilincolorkey.cpp:20
namespace f4m_141c4e350 {
extern void (*DAT_145c0aaf8)();
extern void* DAT_145c0ac18;
extern void (*DAT_145c0ad38)();
extern void* DAT_145c0ae58;
extern void* DAT_145c0af78;
extern void (*DAT_145c0b098)();
extern void (*DAT_145c0b1b8)();
extern void (*DAT_145c0b2d8)();
extern void (*DAT_145c0b3f8)();
extern void* DAT_145c0b758;
extern void (*DAT_145c0b638)();
extern void (*DAT_145c0b518)();
extern uint8_t DAT_145c0b7f3;
extern bool bRegistered;

void NiLinColorKey_CreateFromStream();
void NiLinColorKey_SaveToStream();
void NiLinColorKey_Interpolate();
void NiLinColorKey_Equal();
void NiLinColorKey_Insert();
void NiLinColorKey_Copy();
void NiLinColorKey_CreateArray();
void NiLinColorKey_DeleteArray();

int NiLinColorKey_RegisterLoader()
{
    if (bRegistered) {
        return 0;
    }
    bRegistered = true;
    DAT_145c0aaf8 = NiLinColorKey_CreateFromStream;
    DAT_145c0b7f3 = 20;
    DAT_145c0b638 = NiLinColorKey_SaveToStream;
    DAT_145c0ac18 = 0;
    DAT_145c0b1b8 = NiLinColorKey_Copy;
    DAT_145c0ae58 = 0;
    DAT_145c0b2d8 = NiLinColorKey_CreateArray;
    DAT_145c0af78 = 0;
    DAT_145c0b3f8 = NiLinColorKey_DeleteArray;
    DAT_145c0b758 = 0;
    DAT_145c0ad38 = NiLinColorKey_Interpolate;
    DAT_145c0b098 = NiLinColorKey_Equal;
    DAT_145c0b518 = NiLinColorKey_Insert;
    return 1;
}
}   // namespace f4m_141c4e350

// @f4 0x141c4e400
// NiLinColorKey::RegisterSupportedFunctions   nilincolorkey.cpp:25
namespace f4m_141c4e410 {
extern void* NiAnimationKey_ms_interps[];
extern unsigned __int64 NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern char NiLinColorKey_Equal[];
extern unsigned __int64 NiAnimationKey_ms_interpd1s[];
extern unsigned __int64 NiAnimationKey_ms_interpd2s[];
extern unsigned __int64 NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_inserts[];
void NiLinColorKey_Interpolate();
void NiLinColorKey_Insert();

void NiLinColorKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiLinColorKey_Interpolate;
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinColorKey_Equal;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)NiLinColorKey_Insert;
}
}   // namespace f4m_141c4e410

// @f4 0x141c4e580
// NiLinColorKey::SaveToStream   nilincolorkey.cpp:127
namespace f4m_141c4e590 {
struct Element20_141c4e590 { uint32_t v[5]; };
void NiColorKey_SaveBinary(void* self, Element20_141c4e590* e);
void ProcessElements_141c4e590(void* self, Element20_141c4e590* p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiColorKey_SaveBinary(self, p + i); }
}   // namespace f4m_141c4e590

// @f4 0x141c4e5e0
// NiLinColorKey::Copy   nilincolorkey.cpp:37
namespace f4m_141c4e5f0 {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiLinColorKey_Copy(uint32_t *argument1,uint32_t *argument2)
{
  *argument1 = *argument2;
  argument1[1] = argument2[1];
  argument1[2] = argument2[2];
  argument1[3] = argument2[3];
  argument1[4] = argument2[4];
  return;
}
}   // namespace f4m_141c4e5f0

// @f4 0x141c4e6d0
// NiLinColorKey::DeleteArray   nilincolorkey.cpp:51
namespace f4m_141c4e6e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiLinColorKey_DeleteArray(void* apArg1)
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
}   // namespace f4m_141c4e6e0

// @f4 0x141c4e910
// NiLinColorKey::Interpolate   nilincolorkey.cpp:58
namespace f4m_141c4e920 {
// src: PC_PDB_2019 0x141c4e920

class NiAnimationKey {
public:
    float m_fTime;                                          // 0x00
};

class NiColor {
public:
    float r;                                                // 0x00
    float g;                                                // 0x04
    float b;                                                // 0x08
    float a;                                                // 0x0c

    NiColor operator*(float f) const
    {
        NiColor out(*this);
        out.r *= f;
        out.g *= f;
        out.b *= f;
        out.a *= f;
        return out;
    }

    NiColor operator+(const NiColor& other) const
    {
        NiColor out(*this);
        out.r += other.r;
        out.g += other.g;
        out.b += other.b;
        out.a += other.a;
        return out;
    }
};

class NiColorKey : public NiAnimationKey {
public:
    NiColor m_Color;                                        // 0x04
};

class NiLinColorKey : public NiColorKey {
public:
    static void Interpolate(float fTime, NiAnimationKey const* pkKey0,
                            NiAnimationKey const* pkKey1, void* pvResult);
};

void NiLinColorKey::Interpolate(float fTime, NiAnimationKey const* pkKey0,
                                NiAnimationKey const* pkKey1, void* pvResult)
{
    const NiColorKey* key0 = (const NiColorKey*)pkKey0;
    const NiColorKey* key1 = (const NiColorKey*)pkKey1;
    NiColor* result = (NiColor*)pvResult;

    *result = key1->m_Color * fTime + key0->m_Color * (1.0f - fTime);
}
}   // namespace f4m_141c4e920

// @f4 0x141c4e9e0
// NiLinColorKeyautoloader::NiLinColorKeyautoloader   nilincolorkey.cpp:20
namespace f4m_141c4e9f0 {
extern int NiLinColorKeyautoloaderresult;
int NiLinColorKey_RegisterLoader(void*);

void* NiLinColorKeyautoloader_ctor(void* apArg1)
{
    NiLinColorKeyautoloaderresult = NiLinColorKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace f4m_141c4e9f0

// @f4 0x141c4ea00
// NiLinColorKey::Equal   nilincolorkey.inl:28
namespace f4m_141c4ea10 {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiColorKey_Equal();

void NiLinColorKey_Equal_2(void)
{
    NiColorKey_Equal();
    return;
}
}   // namespace f4m_141c4ea10

// @f4 0x142af2050
// `dynamic initializer for 'theNiLinColorKeyautoloader''   nilincolorkey.cpp:20
namespace f4m_142af2060 {
extern uint32_t NiLinColorKeyautoloaderresult;
uint32_t NiLinColorKey_RegisterLoader();

void init_theNiLinColorKeyautoloader()
{
    NiLinColorKeyautoloaderresult = NiLinColorKey_RegisterLoader();
}
}   // namespace f4m_142af2060
