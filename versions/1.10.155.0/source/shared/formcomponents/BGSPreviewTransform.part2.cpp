#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140054a20
// BGSPreviewTransform::Load   bgspreviewtransform.cpp:70
namespace f4m_140054a20 {
extern "C" void TESFile_GetChunkData(void* a, uint32_t* out, uint32_t n);

void BGSPreviewTransform_Load(char* self, void* p)
{
    if (p) {
        uint32_t out = 0;
        TESFile_GetChunkData(p, &out, 4);
        *(uint64_t*)(self + 8) = out;
    }
}
}   // namespace f4m_140054a20

// @f4 0x140054a60
// BGSPreviewTransform::InitComponent   bgspreviewtransform.cpp:84
namespace f4m_140054a60 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436ce3d8[];
extern unsigned char DAT_1436cb140[];

void BGSPreviewTransform_InitComponent(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value61 == 0)) {
        if (!(arg2 == 0)) {
            const uint32_t value241 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
            outputValue1 = value241;
            if (!(value241 == 0)) {
                const uint64_t callResult411 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
                TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult411);
                const uint32_t value591 = outputValue1;
                const uint64_t callResult631 = TESForm_GetFormByNumericID(value591);
                const uint64_t callResult951 = RTDynamicCast(callResult631, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436ce3d8), 0);
                *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult951;
            }
        }
    }
}
}   // namespace f4m_140054a60
