#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <immintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14018b370
// BSTempEffectGeometryDecal::IsFading   bstempeffectgeometrydecal.h:148
namespace f4m_14018b380 {
// movzx eax, byte ptr [rcx + 0xca]. // src: reasoned name

unsigned char BSTempEffectGeometryDecal_IsFading(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xca);
}
}   // namespace f4m_14018b380
