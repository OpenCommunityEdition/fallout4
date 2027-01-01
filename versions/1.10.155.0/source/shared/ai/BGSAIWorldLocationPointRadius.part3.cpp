#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>
#include <xmmintrin.h>

// @f4 0x140007d90
// BGSAIWorldLocationPointRadius::Clone   bgsaiworldlocationpointradius.cpp:121
namespace f4m_140007d90 {
struct BGSAIWorldLocationPointRadius;

struct BGSAIWorldLocationPointRadius
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* pParentCell; // +0x18
    void* pWorldSpace; // +0x20
    float fRadius; // +0x28
};

extern __declspec(thread) int etMemContextS;
void BGSAIWorldLocationPointRadius_Allocate(void*, void*, void*, float);

void BGSAIWorldLocationPointRadius_Clone(BGSAIWorldLocationPointRadius* apThis)
{
    int value = etMemContextS;
    etMemContextS = 0x70;
    BGSAIWorldLocationPointRadius_Allocate(&apThis->m8, apThis->pParentCell, apThis->pWorldSpace, apThis->fRadius);
    etMemContextS = value;
}
}   // namespace f4m_140007d90
