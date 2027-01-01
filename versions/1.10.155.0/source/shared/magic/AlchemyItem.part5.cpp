#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <cstdint>
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <string.h>

// @f4 0x14006a690
// TESFile::GetChunkFormID<BGSSoundDescriptorForm>   tesfile.h:600
namespace f4m_14006a690 {
extern bool TESFile_GetChunkData(void* stream, void* destination, uint32_t bytes);

// src: reasoned name; reads a 32-bit value and widens it when the stream read succeeds.
bool ReadWidenedUnsignedValue(void* stream, uint64_t* output)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData(stream, &value, sizeof(value));
    if (result)
        *output = value;
    return result;
}
}   // namespace f4m_14006a690

// @f4 0x14006b0c0
// AlchemyItem::Data::LoadAddictionName   alchemyitem.h:262
namespace f4m_14006b0c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void BGSLocalizedString_LoadChunk(void*);

void AlchemyItem_Data_LoadAddictionName(Object* apArg1)
{
    BGSLocalizedString_LoadChunk(&apArg1->m20);
}
}   // namespace f4m_14006b0c0
