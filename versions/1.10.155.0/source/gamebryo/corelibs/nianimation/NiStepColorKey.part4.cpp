#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <new>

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
